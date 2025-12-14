# 单元测试CMakeLists.txt

cmake_minimum_required(VERSION 3.16)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找依赖
find_package(OpenCV REQUIRED)
find_package(Eigen3 QUIET)
if(NOT Eigen3_FOUND)
    set(EIGEN3_INCLUDE_DIR "/opt/homebrew/include/eigen3")
endif()

# 头文件
include_directories(
    ${OpenCV_INCLUDE_DIRS}
    ${EIGEN3_INCLUDE_DIR}
    ${PROJECT_SOURCE_DIR}/inc
    ${PROJECT_SOURCE_DIR}/inc/solver
)

# 测试可执行文件输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

# 弹道解算测试
add_executable(test_ballistic
    test_ballistic.cpp
    ${PROJECT_SOURCE_DIR}/src/solver/BallisticSolver.cpp
)
target_link_libraries(test_ballistic ${OpenCV_LIBS})

# EKF测试
add_executable(test_ekf
    test_ekf.cpp
    ${PROJECT_SOURCE_DIR}/src/solver/ExtendedKalmanFilter.cpp
)
target_link_libraries(test_ekf ${OpenCV_LIBS})

message(STATUS "Tests configured successfully!")

