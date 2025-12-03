/**
 * 示例3：生产者-消费者模型
 * 量化指标 1.3：使用缓存区实现多线程通信
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>

// 线程安全的缓冲区类
template<typename T>
class ThreadSafeBuffer {
private:
    std::queue<T> buffer_;
    size_t max_size_;
    std::mutex mutex_;
    std::condition_variable not_full_;   // 缓冲区不满的条件
    std::condition_variable not_empty_;  // 缓冲区不空的条件
    bool stopped_ = false;

public:
    explicit ThreadSafeBuffer(size_t max_size) : max_size_(max_size) {}

    // 生产者调用：放入数据
    bool push(const T& item) {
        std::unique_lock<std::mutex> lock(mutex_);
        
        // 等待缓冲区不满
        not_full_.wait(lock, [this]() {
            return buffer_.size() < max_size_ || stopped_;
        });
        
        if (stopped_) return false;
        
        buffer_.push(item);
        std::cout << "[生产] 放入: " << item 
                  << ", 缓冲区大小: " << buffer_.size() << "\n";
        
        not_empty_.notify_one();  // 通知消费者
        return true;
    }

    // 消费者调用：取出数据
    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(mutex_);
        
        // 等待缓冲区不空
        not_empty_.wait(lock, [this]() {
            return !buffer_.empty() || stopped_;
        });
        
        if (stopped_ && buffer_.empty()) return false;
        
        item = buffer_.front();
        buffer_.pop();
        std::cout << "[消费] 取出: " << item 
                  << ", 缓冲区大小: " << buffer_.size() << "\n";
        
        not_full_.notify_one();  // 通知生产者
        return true;
    }

    // 停止缓冲区
    void stop() {
        std::lock_guard<std::mutex> lock(mutex_);
        stopped_ = true;
        not_full_.notify_all();
        not_empty_.notify_all();
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.size();
    }
};

// 生产者函数
void producer(ThreadSafeBuffer<int>& buffer, int id, int count) {
    for (int i = 0; i < count; ++i) {
        int item = id * 100 + i;
        if (!buffer.push(item)) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    std::cout << "生产者 " << id << " 完成\n";
}

// 消费者函数
void consumer(ThreadSafeBuffer<int>& buffer, int id) {
    int item;
    while (buffer.pop(item)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
    }
    std::cout << "消费者 " << id << " 完成\n";
}

int main() {
    std::cout << "===== 生产者-消费者模型 =====\n";
    std::cout << "缓冲区大小: 5\n";
    std::cout << "2个生产者, 3个消费者\n\n";

    // 创建缓冲区，最大容量为5
    ThreadSafeBuffer<int> buffer(5);

    // 创建生产者线程
    std::thread p1(producer, std::ref(buffer), 1, 8);
    std::thread p2(producer, std::ref(buffer), 2, 8);

    // 创建消费者线程
    std::thread c1(consumer, std::ref(buffer), 1);
    std::thread c2(consumer, std::ref(buffer), 2);
    std::thread c3(consumer, std::ref(buffer), 3);

    // 等待生产者完成
    p1.join();
    p2.join();

    // 等待缓冲区清空
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // 停止缓冲区
    buffer.stop();

    // 等待消费者完成
    c1.join();
    c2.join();
    c3.join();

    std::cout << "\n程序结束\n";
    return 0;
}
