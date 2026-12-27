cmake_minimum_required(VERSION 3.22)
project(utc_clock LANGUAGES CXX)

add_library(utc_clock STATIC src/utc_clock.cc)
target_include_directories(utc_clock PUBLIC include)
target_compile_features(utc_clock PUBLIC cxx_std_17)
set_target_properties(utc_clock PROPERTIES POSITION_INDEPENDENT_CODE ON)
