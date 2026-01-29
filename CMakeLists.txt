cmake_minimum_required(VERSION 3.10)
project(UTMParser)

set(CMAKE_CXX_STANDARD 17)
include_directories(include)

add_executable(utm_parser 
    src/main.cpp 
    src/ShapefileParser.cpp 
    src/UtmProjector.cpp 
    src/SvgRenderer.cpp
)