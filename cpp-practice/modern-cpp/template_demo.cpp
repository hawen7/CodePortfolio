#include <iostream>
#include <array>
#include <type_traits>
#include <string>

/* 编译期定长环形缓冲：容量是模板参数，不需要动态分配 */
template <typename T, std::size_t N>
class StaticRing {
    static_assert(N > 1, "capacity must be > 1");
public:
    bool push(const T& x) {
        if (full()) return false;
        buf_[head_] = x;
        head_ = (head_ + 1) % N;
        ++size_;
        return true;
    }
    bool pop(T& out) {
        if (empty()) return false;
        out = buf_[tail_];
        tail_ = (tail_ + 1) % N;
        --size_;
        return true;
    }
    bool empty() const { return size_ == 0; }
    bool full()  const { return size_ == N; }
    std::size_t size() const { return size_; }
private:
    std::array<T, N> buf_{};
    std::size_t head_ = 0, tail_ = 0, size_ = 0;
};

template <typename T>
T clip(T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }

template <typename... Args>
std::size_t total_length(Args... args) {
    return (std::string(args).size() + ...);       /* C++17 折叠表达式 */
}

int main()
{
    StaticRing<int, 8> r;
    for (int i = 0; i < 10; ++i) if (!r.push(i)) std::cout << "full at " << i << '\n';
    int x;
    while (r.pop(x)) std::cout << x << ' ';
    std::cout << "\nclip=" << clip(150, 0, 100) << '\n';
    std::cout << "chars=" << total_length("abc", "de", "fghi") << '\n';
    static_assert(std::is_same_v<decltype(clip(1, 0, 2)), int>);
    return 0;
}
