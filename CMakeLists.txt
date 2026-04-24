cmake_minimum_required(VERSION 3.10)
project(boost_project)

set(CMAKE_CXX_STANDARD 17)

add_executable(myboostapp main.cpp)

target_link_libraries(myboostapp PRIVATE uring)
