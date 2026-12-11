# Hand Finger Counter (C++ / OpenCV)

A simple program that opens the webcam, finds your hand using skin colour and counts how many fingers are held up.
I made it as a learning project for image processing with OpenCV.

## How it works
1. Grab a frame from the webcam and flip it so it works like a mirror
2. Convert to HSV and keep only skin-coloured pixels (`inRange`)
3. Blur, erode and dilate the mask to remove noise
4. Take the biggest contour as the hand
5. Compute the convex hull and convexity defects
6. Count the defects with an angle under 90 degrees and enough depth (the gaps between fingers), then add 1

The number is shown on the video window, and a second window shows the mask.
Press `Esc` to quit.

## Limitations
- The skin colour range is hard-coded (`Scalar(0,30,60)` to `Scalar(20,150,255)`), so it needs decent lighting and a plain background. Other skin tones or lighting may need different values.
- It can't tell 0 fingers from 1 (the result is always at least 1)
- Max count is capped at 5

## Build
Needs OpenCV 4 and a C++ compiler. I built it in Visual Studio on Windows (x64, linked against the OpenCV libs).
There is also a `CMakeLists.txt`, but I haven't tested it:

```
mkdir build
cd build
cmake ..
cmake --build .
```

## Files
- `main.cpp` - everything (`HandDetector` class + `main`)
