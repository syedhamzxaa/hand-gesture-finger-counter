#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

using namespace cv;
using namespace std;

class Detector
{
public:
    virtual void detect() = 0;
    virtual ~Detector() {}
};

class HandDetector : public Detector
{
private:
    VideoCapture cap;
    Mat frame, hsv, mask;

public:
    HandDetector()
    {
        cap.open(0);
        if (!cap.isOpened())
        {
            cout << "Camera not opened!" << endl;
            exit(0);
        }
    }

    void preprocess()
    {
        cvtColor(frame, hsv, COLOR_BGR2HSV);
        Scalar lower(0, 30, 60);
        Scalar upper(20, 150, 255);
        inRange(hsv, lower, upper, mask);

        GaussianBlur(mask, mask, Size(7, 7), 0);
        erode(mask, mask, Mat(), Point(-1, -1), 2);
        dilate(mask, mask, Mat(), Point(-1, -1), 2);
    }

    int countFingers(vector<Point>& contour, vector<Vec4i>& defects)
    {
        int count = 0;
        for (size_t i = 0; i < defects.size(); i++)
        {
            Vec4i v = defects[i];
            Point s = contour[v[0]];
            Point e = contour[v[1]];
            Point f = contour[v[2]];

            float a = norm(e - s);
            float b = norm(f - s);
            float c = norm(e - f);

            float angle = acos((b * b + c * c - a * a) / (2 * b * c));
            angle = angle * 180 / CV_PI;

            float depth = v[3] / 256.0;

            if (angle < 90 && depth > 20)
                count++;
        }
        return min(count + 1, 5);
    }

    // guesses the gesture from the finger count and the shape of the hand
    // (OpenCV's putText can't draw emojis, so the names are plain text)
    string recognizeGesture(int fingers, vector<Point>& contour)
    {
        Rect box = boundingRect(contour);
        float ratio = (float)box.width / box.height;
        double area = contourArea(contour);

        // thumbs up: one finger and the hand is tall
        if (fingers == 1 && box.height > box.width * 1.5)
            return "THUMBS UP";

        if (fingers == 1)
            return "ONE / FIST";

        // two fingers: narrow = victory, wide = rock
        if (fingers == 2 && ratio < .8)
            return "VICTORY";

        if (fingers == 2 && ratio > .8)
            return "ROCK";

        // three fingers: wide = thumb + index + pinky
        if (fingers == 3 && ratio > .8)
            return "THREE (wide)";

        if (fingers == 3)
            return "THREE";

        if (fingers == 4)
            return "FOUR";

        // five fingers: tall and big = stop, otherwise hello
        if (fingers == 5)
        {
            if (box.height > box.width * 1.3 && area > 12000)
                return "STOP";

            return "HELLO";
        }

        return "UNKNOWN";
    }

    void detect() override
    {
        while (true)
        {
            cap >> frame;
            if (frame.empty()) break;

            flip(frame, frame, 1);
            preprocess();

            vector<vector<Point>> contours;
            findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

            if (!contours.empty())
            {
                int maxIndex = 0;
                double maxArea = contourArea(contours[0]);

                for (int i = 1; i < contours.size(); i++)
                {
                    double area = contourArea(contours[i]);
                    if (area > maxArea)
                    {
                        maxArea = area;
                        maxIndex = i;
                    }
                }

                vector<Point> handContour = contours[maxIndex];
                drawContours(frame, contours, maxIndex,
                    Scalar(0, 255, 0), 2);

                vector<int> hull;
                convexHull(handContour, hull, false, false);

                if (hull.size() > 3)
                {
                    vector<Vec4i> defects;
                    convexityDefects(handContour, hull, defects);

                    int fingers = countFingers(handContour, defects);
                    string gesture = recognizeGesture(fingers, handContour);

                    putText(frame, "Fingers: " + to_string(fingers),
                        Point(30, 40),
                        FONT_HERSHEY_SIMPLEX, 1,
                        Scalar(0, 0, 255), 2);

                    putText(frame, "Gesture: " + gesture,
                        Point(30, 80),
                        FONT_HERSHEY_SIMPLEX, 0.9,
                        Scalar(255, 0, 0), 2);
                }
            }

            imshow("Advanced Hand Gesture Recognition (OOP)", frame);
            imshow("Mask", mask);

            if (waitKey(1) == 27) break;
        }
    }

    ~HandDetector()
    {
        cap.release();
        destroyAllWindows();
    }
};

int main()
{
    Detector* detector = new HandDetector();
    detector->detect();
    delete detector;
    return 0;
}
