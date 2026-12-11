#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

using namespace cv;
using namespace std;

class HandDetector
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
            Point start = contour[v[0]];
            Point end = contour[v[1]];
            Point far = contour[v[2]];

            float a = norm(end - start);
            float b = norm(far - start);
            float c = norm(end - far);

            float angle = acos((b * b + c * c - a * a) / (2 * b * c));
            angle = angle * 180 / CV_PI;

            float depth = v[3] / 256.0;

            if (angle < 90 && depth > 20)
            {
                count++;
                circle(frame, far, 5, Scalar(255, 0, 0), -1);
            }
        }

        return min(count + 1, 5);
    }

    void detect()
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
                drawContours(frame, contours, maxIndex, Scalar(0, 255, 0), 2);

                vector<int> hull;
                convexHull(handContour, hull, false, false);

                if (hull.size() > 3)
                {
                    vector<Vec4i> defects;
                    convexityDefects(handContour, hull, defects);

                    int fingers = countFingers(handContour, defects);

                    putText(frame,
                        "Fingers: " + to_string(fingers),
                        Point(30, 50),
                        FONT_HERSHEY_SIMPLEX,
                        1,
                        Scalar(0, 0, 255),
                        2);
                }
            }

            imshow("Hand Recognition (OOP)", frame);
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
    HandDetector hd;
    hd.detect();
    return 0;
}
