# cpp-practice · C++ 课程实践

两部分：`student-management` 是一个能实际跑的命令行学生管理系统（C++17），
`modern-cpp` 是几个专题小练习，用来练习 RAII、模板、STL 算法和并发。

## 构建（CMake + MinGW）

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build/student-management/sms.exe list
build/modern-cpp/raii_demo.exe
```

也可以直接编译：

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o sms.exe
```

## student-management 用法

```
sms import data/students.csv     # 导入
sms list                        # 列出全部
sms add 2024009 赵敏 女 21 网络工程 88.5
sms find 2024003
sms remove 2024001
sms sort score|id
sms stat                        # 平均分/最高最低/分数段分布
sms export out.csv
```

设计上刻意避开"一个 main 里堆满 printf"：实体、容器管理、持久化分层，
用 `std::unordered_map` 做 id 索引，排序用 `std::stable_sort` + lambda，
文件读写做异常与格式校验。
