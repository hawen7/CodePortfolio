#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

struct Record { std::string name; int score; };

int main()
{
    std::vector<Record> v{{"Li", 86}, {"Han", 92}, {"Wang", 74},
                          {"Zhang", 89}, {"Liu", 58}};

    std::sort(v.begin(), v.end(), [](const Record& a, const Record& b) {
        return a.score > b.score;
    });
    for (const auto& r : v) std::cout << r.name << ':' << r.score << ' ';
    std::cout << '\n';

    auto it = std::find_if(v.begin(), v.end(), [](const Record& r) { return r.score < 60; });
    if (it != v.end()) std::cout << "need retake: " << it->name << '\n';

    int sum = std::accumulate(v.begin(), v.end(), 0,
                              [](int acc, const Record& r) { return acc + r.score; });
    std::cout << "average=" << sum / static_cast<int>(v.size()) << '\n';

    std::vector<int> a{1, 3, 5, 7, 9};
    auto cnt = std::count_if(a.begin(), a.end(), std::bind(std::greater<int>(), std::placeholders::_1, 4));
    std::cout << "greater than 4: " << cnt << '\n';

    std::vector<int> out;
    std::transform(a.begin(), a.end(), std::back_inserter(out), [](int x) { return x * x; });
    for (int x : out) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
