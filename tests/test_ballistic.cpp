/**
 * @file test_ballistic.cpp
 * @brief 弹道解算器单元测试
 * @date 2025-11-05
 */

#include "../inc/solver/BallisticSolver.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

void test_static_target() {
    std::cout << "\n=== 测试静止目标弹道解算 ===" << std::endl;
    
    BallisticSolver solver;
    
    // 测试1: 3米距离，无高度差
    cv::Point3f target(0, 0, 3);
    BallisticSolution sol = solver.solve_simple(target);
    
    std::cout << "目标距离: 3m" << std::endl;
    std::cout << "  飞行时间: " << sol.flight_time << " s" << std::endl;
    std::cout << "  Pitch补偿: " << sol.pitch_compensation * 180 / M_PI << " 度" << std::endl;
    std::cout << "  下降高度: " << sol.drop_height << " m" << std::endl;
    
    assert(sol.valid);
    assert(sol.flight_time > 0 && sol.flight_time < 1.0);
    
    // 测试2: 5米距离，1米高度差
    target = cv::Point3f(0, 1, 5);
    sol = solver.solve_simple(target);
    
    std::cout << "\n目标距离: 5m, 高度: +1m" << std::endl;
    std::cout << "  飞行时间: " << sol.flight_time << " s" << std::endl;
    std::cout << "  Pitch补偿: " << sol.pitch_compensation * 180 / M_PI << " 度" << std::endl;
    
    assert(sol.valid);
    
    std::cout << "✓ 静止目标测试通过" << std::endl;
}

void test_moving_target() {
    std::cout << "\n=== 测试运动目标弹道解算 ===" << std::endl;
    
    BallisticSolver solver;
    
    // 测试: 4米距离，横向运动2m/s
    cv::Point3f current_pos(0, 0, 4);
    cv::Point3f velocity(2, 0, 0);  // 横向2m/s
    
    BallisticSolution sol = solver.solve_moving_target(current_pos, velocity);
    
    std::cout << "目标: 距离4m, 横向速度2m/s" << std::endl;
    std::cout << "  提前量: " << sol.aim_point.x - current_pos.x << " m" << std::endl;
    std::cout << "  飞行时间: " << sol.flight_time << " s" << std::endl;
    
    assert(sol.valid);
    assert(sol.aim_point.x > current_pos.x);  // 提前量应该为正
    
    std::cout << "✓ 运动目标测试通过" << std::endl;
}

void test_performance() {
    std::cout << "\n=== 测试弹道解算性能 ===" << std::endl;
    
    BallisticSolver solver;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // 进行1000次解算
    for (int i = 0; i < 1000; ++i) {
        cv::Point3f target(i * 0.01, 0, 3 + i * 0.005);
        solver.solve_simple(target);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    double avg_time = duration.count() / 1000.0;
    std::cout << "1000次解算平均耗时: " << avg_time << " μs" << std::endl;
    
    assert(avg_time < 100);  // 应该小于100μs
    
    std::cout << "✓ 性能测试通过" << std::endl;
}

int main() {
    std::cout << "\n********************************************" << std::endl;
    std::cout << "   弹道解算器单元测试" << std::endl;
    std::cout << "********************************************" << std::endl;
    
    try {
        test_static_target();
        test_moving_target();
        test_performance();
        
        std::cout << "\n============================================" << std::endl;
        std::cout << "  ✅ 所有测试通过！" << std::endl;
        std::cout << "============================================\n" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ 测试失败: " << e.what() << std::endl;
        return -1;
    }
}

