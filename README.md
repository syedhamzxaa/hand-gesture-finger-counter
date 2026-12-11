# Hand Gesture Recognition (C++ / OpenCV)

A program that opens the webcam, finds your hand using skin colour, counts the fingers held up and then
guesses a gesture. It started as a simple finger counter and was later turned into our 5th semester
Object Oriented Programming lab project, done as a group of two (see the commit history for both versions).
The project report is in [`docs/oop-project-report.pdf`](docs/oop-project-report.pdf).

## How it works
1. Grab a frame from the webcam, flip it like a mirror and convert to HSV
2. Keep only skin-coloured pixels (`inRange`), then blur / erode / dilate the mask to remove noise
3. Take the biggest contour as the hand, compute its convex hull and convexity defects
4. Count the gaps between fingers (defects with an angle under 90 degrees and enough depth) and add 1
5. `recognizeGesture()` picks a gesture from the finger count, the width/height ratio of the bounding box and the contour area

Gestures: THUMBS UP, ONE / FIST, VICTORY, ROCK, THREE, FOUR, STOP, HELLO (otherwise UNKNOWN).
The video window shows the finger count and gesture, a second window shows the mask. Press `Esc` to quit.

## OOP part
- `Detector` is an abstract base class with a pure virtual `detect()`
- `HandDetector` inherits from it and overrides `detect()`
- `main()` holds a `Detector*`, so the detector is used through the base class (runtime polymorphism)
- The webcam is opened in the constructor and released in the destructor

## Build
Needs OpenCV 4 and a C++ compiler. I built it in Visual Studio on Windows (x64, linked against the OpenCV libs).
It can also be built with CMake (`CMakeLists.txt`):

```
mkdir build
cd build
cmake ..
cmake --build .
```

## Limitations
- The skin colour range is hard-coded (`Scalar(0,30,60)` to `Scalar(20,150,255)`), so it needs decent lighting and a plain background
- The gesture rules are simple thresholds, so they are not very reliable (a fist and one finger can't be told apart)
- The finger count is always at least 1 and at most 5

## Files
- `main.cpp` - `Detector`, `HandDetector` and `main`
