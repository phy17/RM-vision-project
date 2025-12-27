/**
 * @file multithread_buffer.cpp
 * @brief C++ 多线程生产者-消费者模型 (模拟视觉系统)
 *
 * 场景：
 * 1. 生产者线程：模拟摄像头采集，生产帧ID
 * 2. 消费者线程：模拟视觉算法处理，消耗帧ID
 * 3. 安全缓冲区：线程安全的队列，带有容量限制
 */

#include <chrono>  // 用于模拟耗时
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

// === 1. 定义一个线程安全的有界缓冲区 ===
class SafeBuffer {
private:
    std::queue<int> queue;              // 实际存储数据的队列
    int capacity;                       // 缓冲区最大容量
    std::mutex mtx;                     // 互斥锁：保护队列
    std::condition_variable not_full;   // 条件变量：不满（可以生产）
    std::condition_variable not_empty;  // 条件变量：不空（可以消费）

public:
    SafeBuffer(int size) : capacity(size) {}

    // 生产者调用：放入数据
    void push(int frame_id) {
        // uniquely_lock 类似全自动的 lock/unlock
        std::unique_lock<std::mutex> lock(mtx);

        // 如果满了，就等待 (wait会自动释放锁，被唤醒后重新拿锁)
        // 这里的 lambda 表达式是等待条件：当 queue.size() < capacity 时才继续
        not_full.wait(lock, [this]() { return queue.size() < capacity; });

        // 放入数据
        queue.push(frame_id);
        std::cout << "[生产者] 采集图像 Frame: " << frame_id << " (缓冲区: " << queue.size() << "/"
                  << capacity << ")" << std::endl;

        // 通知消费者：现在虽然不空了，你可以来取了
        not_empty.notify_one();
    }

    // 消费者调用：取出数据
    int pop() {
        std::unique_lock<std::mutex> lock(mtx);

        // 如果空了，就等待
        // 等待条件：当 !queue.empty() 时才继续
        not_empty.wait(lock, [this]() { return !queue.empty(); });

        // 取出数据
        int frame_id = queue.front();
        queue.pop();
        std::cout << "    [消费者] 处理图像 Frame: " << frame_id << " (缓冲区: " << queue.size()
                  << "/" << capacity << ")" << std::endl;

        // 通知生产者：现在不满了，你可以继续生产了
        not_full.notify_one();

        return frame_id;
    }
};

// === 2. 生产者任务 (模拟摄像头) ===
void camera_task(SafeBuffer& buffer, int total_frames) {
    for (int i = 1; i <= total_frames; ++i) {
        // 模拟采集耗时 (比如 30fps = 33ms)
        std::this_thread::sleep_for(std::chrono::milliseconds(33));
        buffer.push(i);
    }
}

// === 3. 消费者任务 (模拟图像处理) ===
void processor_task(SafeBuffer& buffer, int total_frames) {
    for (int i = 1; i <= total_frames; ++i) {
        int frame = buffer.pop();
        // 模拟处理耗时 (假设处理需要 50ms，比采集慢，会造成堆积)
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int main() {
    // 创建一个容量为 5 的缓冲区
    SafeBuffer buffer(5);

    int total_frames = 20;  // 模拟跑20帧

    std::cout << "=== 视觉多线程系统启动 ===" << std::endl;

    // 创建并启动线程
    // std::ref 用于传递引用
    std::thread t1(camera_task, std::ref(buffer), total_frames);
    std::thread t2(processor_task, std::ref(buffer), total_frames);

    // 等待线程结束 (join)
    t1.join();
    t2.join();

    std::cout << "=== 系统运行结束 ===" << std::endl;
    return 0;
}
