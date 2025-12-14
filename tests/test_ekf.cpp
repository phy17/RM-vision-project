/**
 * @file test_ekf.cpp
 * @brief 扩展卡尔曼滤波器单元测试
 * @date 2025-11-05
 */

#include "../inc/solver/ExtendedKalmanFilter.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

void test_initialization() {
    std::cout << "\n=== 测试EKF初始化 ===" << std::endl;
    
    ExtendedKalmanFilter ekf;
    
    assert(!ekf.is_initialized());
    
    cv::Point3f init_pos(1, 2, 3);
    cv::Point3f init_vel(0.5, 0, 0);
    
    ekf.init(init_pos, init_vel);
    
    assert(ekf.is_initialized());
    
    cv::Point3f pos, vel, acc;
    ekf.get_state(pos, vel, acc);
    
    assert(std::abs(pos.x - init_pos.x) < 1e-6);
    assert(std::abs(vel.x - init_vel.x) < 1e-6);
    
    std::cout << "初始化位置: (" << pos.x << ", " << pos.y << ", " << pos.z << ")" << std::endl;
    std::cout << "初始化速度: (" << vel.x << ", " << vel.y << ", " << vel.z << ")" << std::endl;
    std::cout << "✓ 初始化测试通过" << std::endl;
}

void test_predict_update() {
    std::cout << "\n=== 测试EKF预测和更新 ===" << std::endl;
    
    ExtendedKalmanFilter ekf(0.033);  // 30fps
    
    // 初始化
    cv::Point3f init_pos(0, 0, 5);
    ekf.init(init_pos);
    
    // 模拟匀速运动（1m/s向右）
    for (int i = 1; i <= 10; ++i) {
        // 预测
        cv::Point3f pred = ekf.predict();
        
        // 模拟测量（带少量噪声）
        cv::Point3f meas(i * 0.033 * 1.0, 0, 5);  // 1m/s * 时间
        
        // 更新
        cv::Point3f updated = ekf.update(meas);
        
        if (i == 10) {
            cv::Point3f vel = ekf.get_velocity();
            double speed = ekf.get_speed();
            
            std::cout << "第10帧后:" << std::endl;
            std::cout << "  估计位置: (" << updated.x << ", " << updated.y << ", " << updated.z << ")" << std::endl;
            std::cout << "  估计速度: " << speed << " m/s" << std::endl;
            
            // 速度应该接近1m/s
            assert(std::abs(speed - 1.0) < 0.5);
        }
    }
    
    std::cout << "✓ 预测更新测试通过" << std::endl;
}

void test_prediction_ahead() {
    std::cout << "\n=== 测试提前预测 ===" << std::endl;
    
    ExtendedKalmanFilter ekf;
    
    cv::Point3f init_pos(0, 0, 5);
    cv::Point3f init_vel(2, 0, 0);  // 2m/s
    
    ekf.init(init_pos, init_vel);
    
    // 预测0.5秒后的位置
    cv::Point3f future_pos = ekf.predict_ahead(0.5);
    
    std::cout << "当前位置: (" << init_pos.x << ", " << init_pos.y << ", " << init_pos.z << ")" << std::endl;
    std::cout << "0.5秒后预测: (" << future_pos.x << ", " << future_pos.y << ", " << future_pos.z << ")" << std::endl;
    
    // x方向应该移动约1m (2m/s * 0.5s)
    assert(std::abs(future_pos.x - 1.0) < 0.2);
    
    std::cout << "✓ 提前预测测试通过" << std::endl;
}

void test_spinning_detection() {
    std::cout << "\n=== 测试陀螺运动检测 ===" << std::endl;
    
    ExtendedKalmanFilter ekf(0.033);
    
    // 模拟圆周运动
    float radius = 1.0;  // 1米半径
    float angular_vel = 6.28;  // 1转/秒
    
    cv::Point3f init_pos(radius, 0, 5);
    ekf.init(init_pos);
    
    for (int i = 1; i <= 20; ++i) {
        float angle = angular_vel * i * 0.033;
        cv::Point3f pos(radius * std::cos(angle), radius * std::sin(angle), 5);
        
        ekf.predict();
        ekf.update(pos);
    }
    
    bool is_spin = ekf.is_spinning();
    
    std::cout << "圆周运动检测: " << (is_spin ? "是陀螺" : "非陀螺") << std::endl;
    
    // 圆周运动应该被检测为陀螺
    assert(is_spin);
    
    std::cout << "✓ 陀螺检测测试通过" << std::endl;
}

int main() {
    std::cout << "\n********************************************" << std::endl;
    std::cout << "   扩展卡尔曼滤波器单元测试" << std::endl;
    std::cout << "********************************************" << std::endl;
    
    try {
        test_initialization();
        test_predict_update();
        test_prediction_ahead();
        test_spinning_detection();
        
        std::cout << "\n============================================" << std::endl;
        std::cout << "  ✅ 所有测试通过！" << std::endl;
        std::cout << "============================================\n" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ 测试失败: " << e.what() << std::endl;
        return -1;
    }
}

