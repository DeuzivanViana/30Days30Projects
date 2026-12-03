cmake_minimum_required(VERSION 3.30)
project(wc)

add_executable(wc
  main.cpp
)

target_include_directories(wc PUBLIC include)
target_link_libraries(wc PUBLIC m)
