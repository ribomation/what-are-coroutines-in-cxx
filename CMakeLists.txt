cmake_minimum_required(VERSION 3.25)
project(hello_coroutine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(-Wall)

add_executable(simple-task simple-task.cxx)
add_executable(simple-producer simple-producer.cxx)
add_executable(simple-generator simple-generator.cxx)
add_executable(simple-iterator simple-iterator.cxx)


