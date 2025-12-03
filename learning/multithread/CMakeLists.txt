cmake_minimum_required(VERSION 3.10)
project(MultiThreadDemo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# 示例1：基础线程
add_executable(01_basic_thread 01_basic_thread.cpp)
target_link_libraries(01_basic_thread Threads::Threads)

# 示例2：互斥锁
add_executable(02_mutex_example 02_mutex_example.cpp)
target_link_libraries(02_mutex_example Threads::Threads)

# 示例3：生产者-消费者模型
add_executable(03_producer_consumer 03_producer_consumer.cpp)
target_link_libraries(03_producer_consumer Threads::Threads)
