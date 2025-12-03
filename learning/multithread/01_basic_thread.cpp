/**
 * 示例1：C++ 多线程基础
 * 学习目标：std::thread 的创建和使用
 */

#include <iostream>
#include <thread>
#include <vector>

// 普通函数作为线程任务
void task1(int id) {
    std::cout << "线程 " << id << " 开始执行\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "线程 " << id << " 执行完毕\n";
}

// 带返回值的任务（通过引用传递结果）
void task2(int a, int b, int& result) {
    result = a + b;
    std::cout << "计算结果: " << a << " + " << b << " = " << result << "\n";
}

int main() {
    std::cout << "===== 示例1：创建单个线程 =====\n";
    std::thread t1(task1, 1);
    t1.join();  // 等待线程完成

    std::cout << "\n===== 示例2：创建多个线程 =====\n";
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(task1, i);
    }
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n===== 示例3：Lambda 表达式 =====\n";
    int x = 10;
    std::thread t3([&x]() {
        x *= 2;
        std::cout << "Lambda 线程: x = " << x << "\n";
    });
    t3.join();

    std::cout << "\n===== 示例4：传递引用获取结果 =====\n";
    int result = 0;
    std::thread t4(task2, 100, 200, std::ref(result));
    t4.join();
    std::cout << "主线程获取结果: " << result << "\n";

    std::cout << "\n===== 示例5：detach 分离线程 =====\n";
    std::thread t5([]() {
        std::cout << "分离线程执行中...\n";
    });
    t5.detach();  // 分离后线程独立运行
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    std::cout << "\n程序结束\n";
    return 0;
}
