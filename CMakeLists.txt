cmake_minimum_required(VERSION 3.10)
project(multithread)

set(CMAKE_CXX_STANDART 17)

find_package(Threads REQUIRED)
add_executable(multithread
    main.cpp
    queue.cpp
    producer.cpp
    consumer.cpp
)
target_link_libraries(multithread Threads::Threads stdc++fs)
target_compile_options(multithread PRIVATE -Wall)