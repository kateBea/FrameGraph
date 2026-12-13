cmake_minimum_required(VERSION 3.23)
project(FrameGraph)


add_executable(${PROJECT_NAME} main.cc)

target_include_directories(${PROJECT_NAME} PRIVATE /include)