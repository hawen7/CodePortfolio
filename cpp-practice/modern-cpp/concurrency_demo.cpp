#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

/* 线程安全队列 + 条件变量，练习经典生产者消费者模型 */
template <typename T>
class BlockingQueue {
public:
    void push(T v) {
        { std::lock_guard<std::mutex> lk(mu_); q_.push(std::move(v)); }
        cv_.notify_one();
    }
    bool pop(T& out) {
        std::unique_lock<std::mutex> lk(mu_);
        cv_.wait(lk, [this] { return !q_.empty() || closed_; });
        if (q_.empty()) return false;
        out = std::move(q_.front());
        q_.pop();
        return true;
    }
    void close() {
        { std::lock_guard<std::mutex> lk(mu_); closed_ = true; }
        cv_.notify_all();
    }
private:
    std::queue<T> q_;
    std::mutex mu_;
    std::condition_variable cv_;
    bool closed_ = false;
};

int main()
{
    BlockingQueue<int> q;
    std::mutex out_mu;
    std::vector<std::thread> consumers;
    for (int i = 0; i < 3; ++i) {
        consumers.emplace_back([&, i] {
            int v;
            while (q.pop(v)) {
                std::lock_guard<std::mutex> lk(out_mu);
                std::cout << "consumer " << i << " got " << v << '\n';
            }
        });
    }
    for (int i = 0; i < 12; ++i) q.push(i);
    q.close();
    for (auto& t : consumers) t.join();
    std::cout << "done\n";
    return 0;
}
