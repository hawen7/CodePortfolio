#include <iostream>
#include <memory>
#include <fstream>
#include <vector>
#include <utility>

/* RAII：析构即释放，异常路径也不会泄漏 */
class FileGuard {
public:
    explicit FileGuard(const std::string& path) : f_(path) {
        if (!f_) throw std::runtime_error("open failed: " + path);
    }
    ~FileGuard() { std::cout << "[FileGuard] closed\n"; }
    std::ofstream& get() { return f_; }
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
private:
    std::ofstream f_;
};

struct Buffer {
    std::vector<int> v;
    Buffer(std::initializer_list<int> l) : v(l) { std::cout << "ctor\n"; }
    Buffer(const Buffer& o) : v(o.v) { std::cout << "copy\n"; }
    Buffer(Buffer&& o) noexcept : v(std::move(o.v)) { std::cout << "move\n"; }
};

int main()
{
    auto p = std::make_unique<Buffer>(Buffer{1, 2, 3, 4, 5});
    std::shared_ptr<Buffer> shared = std::move(p);   /* unique_ptr -> shared_ptr */
    std::cout << "use_count=" << shared.use_count() << " size=" << shared->v.size() << '\n';

    Buffer moved = std::move(*shared);               /* 触发移动构造 */
    std::cout << "moved size=" << moved.v.size() << " origin=" << shared->v.size() << '\n';

    try {
        FileGuard g("raii_demo_output.txt");
        g.get() << "written by RAII guard\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
    return 0;
}
