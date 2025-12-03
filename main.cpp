/**
 * @file main.cpp
 * @brief Vision_Project 主程序入口
 * @details 实现多线程流水线架构，协调图像采集、推理、目标筛选、位置解算和串口通信
 * @date 2025-11-02
 * @author 视觉组
 */

#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/cudaimgproc.hpp>
#include <cuda_runtime.h>
#include "ProcImg.h"

/**
 * @brief 主函数
 * @details 
 * 1. 检查GPU设备
 * 2. 创建ProcImg对象（初始化所有子模块）
 * 3. 创建4个工作线程
 *    - Thread 1: readFrame()     - 图像采集
 *    - Thread 2: preprocImage()  - 图像预处理
 *    - Thread 3: predictFrame()  - 推理、筛选、解算
 *    - Thread 4: show() (可选)  - 结果显示
 * 4. 等待所有线程结束
 * 
 * @return int 程序退出码（0=成功，-1=失败）
 */
int main()
{
    using namespace cv;

    try {
        // 1. 检查CUDA GPU设备（Xavier NX）
        std::cout << "\n==================== NVIDIA Xavier NX 视觉系统 ====================" << std::endl;
        std::cout << "平台: Linux ARM64 with CUDA" << std::endl;
        
        // 获取支持CUDA的GPU数量
        int gpu_count = cuda::getCudaEnabledDeviceCount();
        if (gpu_count == 0) {
            std::cerr << "错误: 找不到CUDA GPU设备!" << std::endl;
            std::cerr << "请确保NVIDIA驱动已正确安装" << std::endl;
            return -1;
        }
        std::cout << "✓ 检测到 " << gpu_count << " 个CUDA GPU设备" << std::endl;
        std::cout << "================================================================\n" << std::endl;

        // 2. 创建主控制对象
        // ProcImg构造函数会自动初始化所有子模块：
        // - DHCamera：大恒工业相机
        // - inference：TensorRT推理引擎
        // - target：目标筛选模块
        // - solvePos：位置解算模块
        // - serial_port：串口通信模块
        ProcImg PI;

    // 3. 创建多线程流水线
    // 使用std::ref()传递引用，避免对象拷贝
    
    // Thread 1: 图像采集线程
    // 功能：不断从相机读取图像，放入队列t1_frames
    std::thread t1(&ProcImg::readFrame, std::ref(PI));
    
    // Thread 2: 图像预处理线程
    // 功能：从队列取出图像，进行预处理（Resize、归一化等），放入队列t2_buffers
    std::thread t2(&ProcImg::preprocImage, std::ref(PI));
    
    // Thread 3: 推理与解算线程
    // 功能：执行TensorRT推理、后处理、目标筛选、PnP解算、串口发送
    std::thread t3(&ProcImg::predictFrame, std::ref(PI));
    
    // Thread 4（可选）: 卡尔曼滤波线程
    // 功能：卡尔曼滤波预测、串口双向通信
    // 注意：当前版本未启用，需要配合下位机反馈云台角度数据
    // std::thread t4(&ProcImg::kalman, std::ref(PI));

#ifdef SHOW_OUTPUT
    // 在主线程中显示（MacOS GUI必须在主线程）
    std::cout << "\n==================== 开始视频播放 ====================" << std::endl;
    std::cout << "提示：" << std::endl;
    std::cout << "  - 按 'q' 或 ESC 键退出" << std::endl;
    std::cout << "  - 按 's' 键保存截图" << std::endl;
    std::cout << "  - 按 空格 键暂停/继续" << std::endl;
    std::cout << "======================================================\n" << std::endl;
    
    PI.show();  // 在主线程中显示
#else
    // 4. 等待所有工作线程结束
    // 注意：正常情况下这些线程会无限循环，只有异常或用户退出时才会结束
    t1.join();
    t2.join();
    t3.join();
#endif
    // t4.join();

        std::cout << "\n程序正常退出" << std::endl;
        return 0;
        
    } catch (const InitializationException& e) {
        ErrorLogger::log_fatal(e, "System Initialization");
        std::cerr << "提示：请检查配置文件、相机连接、模型文件等" << std::endl;
        return -1;
    } catch (const VisionSystemException& e) {
        ErrorLogger::log_fatal(e, "Vision System Runtime");
        return -1;
    } catch (const std::exception& e) {
        ErrorLogger::log_fatal(e, "Unexpected Error");
        return -1;
    } catch (...) {
        std::cerr << "\n========== UNKNOWN ERROR ==========" << std::endl;
        std::cerr << "An unknown error occurred!" << std::endl;
        std::cerr << "===================================\n" << std::endl;
        return -1;
    }
}