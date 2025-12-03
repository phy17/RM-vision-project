/**
 * 示例2：互斥锁 (Mutex)
 * 学习目标：解决多线程竞争问题
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

// 全局变量
int counter = 0;
std::mutex mtx;

// 不安全的增加（会出现竞争）
void unsafe_increment(int times) {
    for (int i = 0; i < times; ++i) {
        counter++;  // 不安全！多线程同时修改
    }
}

// 使用 mutex 保护的安全增加
void safe_increment(int times) {
    for (int i = 0; i < times; ++i) {
        mtx.lock();
        counter++;
        mtx.unlock();
    }
}

// 使用 lock_guard（推荐，RAII 风格）
void safe_increment_raii(int times) {
    for (int i = 0; i < times; ++i) {
        std::lock_guard<std::mutex> lock(mtx);
        counter++;
    }  // 离开作用域自动解锁
}

// 使用 unique_lock（更灵活）
void safe_increment_unique(int times) {
    for (int i = 0; i < times; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        counter++;
        lock.unlock();  // 可以手动解锁
        // 做其他不需要锁的操作...
    }
}

int main() {
    const int NUM_THREADS = 10;
    const int INCREMENTS = 10000;

    // 测试1：不安全的多线程（结果不正确）
    std::cout << "===== 测试1：不安全的多线程 =====\n";
    counter = 0;
    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(unsafe_increment, INCREMENTS);
        }
        for (auto& t : threads) {
            t.join();
        }
    }
    std::cout << "期望值: " << NUM_THREADS * INCREMENTS << "\n";
    std::cout << "实际值: " << counter << " (可能不正确)\n";

    // 测试2：使用 mutex 保护
    std::cout << "\n===== 测试2：使用 mutex =====\n";
    counter = 0;
    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(safe_increment, INCREMENTS);
        }
        for (auto& t : threads) {
            t.join();
        }
    }
    std::cout << "期望值: " << NUM_THREADS * INCREMENTS << "\n";
    std::cout << "实际值: " << counter << " (正确)\n";

    // 测试3：使用 lock_guard（推荐）
    std::cout << "\n===== 测试3：使用 lock_guard (推荐) =====\n";
    counter = 0;
    {
        std::vector<std::thread> threads;
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(safe_increment_raii, INCREMENTS);
        }
        for (auto& t : threads) {
            t.join();
        }
    }
    std::cout << "期望值: " << NUM_THREADS * INCREMENTS << "\n";
    std::cout << "实际值: " << counter << " (正确)\n";

    return 0;
}
