cmake_minimum_required(VERSION 3.10)
project(hand_finger_counter)

set(CMAKE_CXX_STANDARD 11)

find_package(OpenCV REQUIRED)

add_executable(hand_finger_counter main.cpp)
target_link_libraries(hand_finger_counter ${OpenCV_LIBS})
