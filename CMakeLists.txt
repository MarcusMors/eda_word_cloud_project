cmake_minimum_required(VERSION 3.15)
project(kfr_test)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(KFR CONFIG REQUIRED)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE kfr kfr_dsp)
# target_link_libraries(main kfr::kfr)
