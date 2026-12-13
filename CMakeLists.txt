cmake_minimum_required(VERSION 3.23)
project(FrameGraph)

# Build the graph as static library and link to samples

target_include_directories(${PROJECT_NAME} PRIVATE /include)