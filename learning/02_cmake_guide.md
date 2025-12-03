# CMake 学习指南

## 量化指标 1.1 要求
- ✅ cmake 编译源码（OpenCV, contribute）
- ✅ 掌握 CMakeLists.txt 的编写

---

## 一、CMake 基础概念

CMake 是跨平台构建工具，通过 `CMakeLists.txt` 描述如何编译项目。

### 基本流程
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

---

## 二、CMakeLists.txt 语法

### 2.1 最小示例
```cmake
cmake_minimum_required(VERSION 3.10)
project(MyProject)
add_executable(my_app main.cpp)
```

### 2.2 设置 C++ 标准
```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

### 2.3 添加头文件目录
```cmake
include_directories(${PROJECT_SOURCE_DIR}/inc)
```

### 2.4 链接库
```cmake
find_package(Threads REQUIRED)
find_package(OpenCV REQUIRED)
target_link_libraries(my_app Threads::Threads ${OpenCV_LIBS})
```

---

## 三、编译 OpenCV 源码（Linux）

### 3.1 安装依赖
```bash
sudo apt update
sudo apt install -y build-essential cmake git pkg-config
sudo apt install -y libjpeg-dev libpng-dev libtiff-dev
sudo apt install -y libavcodec-dev libavformat-dev libswscale-dev
sudo apt install -y libgtk-3-dev libatlas-base-dev gfortran
```

### 3.2 下载源码
```bash
cd ~
git clone https://github.com/opencv/opencv.git
git clone https://github.com/opencv/opencv_contrib.git
cd opencv && git checkout 4.8.0
cd ../opencv_contrib && git checkout 4.8.0
```

### 3.3 编译
```bash
cd ~/opencv && mkdir build && cd build
cmake -D CMAKE_BUILD_TYPE=RELEASE \
      -D CMAKE_INSTALL_PREFIX=/usr/local \
      -D OPENCV_EXTRA_MODULES_PATH=~/opencv_contrib/modules \
      -D OPENCV_ENABLE_NONFREE=ON \
      ..
make -j$(nproc)
sudo make install
```

---

## 四、项目中使用 OpenCV

```cmake
cmake_minimum_required(VERSION 3.10)
project(OpenCVDemo)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(demo main.cpp)
target_link_libraries(demo ${OpenCV_LIBS})
```

---

## 五、本项目 CMakeLists.txt 分析

查看 `/Users/phy/Vision_Project-main/CMakeLists.txt` 学习实际项目写法。
