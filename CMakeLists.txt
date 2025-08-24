cmake_minimum_required(VERSION 3.10)
project(RedDotTracker)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Add executable
add_executable(red_tracker src/track_red.cpp)

# Link OpenCV libraries
target_link_libraries(red_tracker ${OpenCV_LIBS})
