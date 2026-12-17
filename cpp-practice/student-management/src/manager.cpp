#include "manager.h"
#include <algorithm>
#include <numeric>

void StudentManager::rebuild_index()
{
    index_.clear();
    for (size_t i = 0; i < data_.size(); ++i) index_[data_[i].id()] = i;
}

bool StudentManager::add(const Student& s)
{
    if (index_.count(s.id())) return false;
    index_[s.id()] = data_.size();
    data_.push_back(s);
    return true;
}

bool StudentManager::remove(int id)
{
    auto it = index_.find(id);
    if (it == index_.end()) return false;
    data_.erase(data_.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuild_index();                        /* vector 下标变化，重建索引 */
    return true;
}

const Student* StudentManager::find_by_id(int id) const
{
    auto it = index_.find(id);
    return it == index_.end() ? nullptr : &data_[it->second];
}

std::vector<Student> StudentManager::find_by_name(const std::string& name) const
{
    std::vector<Student> out;
    for (const auto& s : data_) if (s.name().find(name) != std::string::npos) out.push_back(s);
    return out;
}

void StudentManager::sort_by_score(bool desc)
{
    std::stable_sort(data_.begin(), data_.end(), [desc](const Student& a, const Student& b) {
        return desc ? a.score() > b.score() : a.score() < b.score();
    });
    rebuild_index();
}

void StudentManager::sort_by_id()
{
    std::stable_sort(data_.begin(), data_.end(),
                     [](const Student& a, const Student& b) { return a.id() < b.id(); });
    rebuild_index();
}

Stats StudentManager::statistics() const
{
    Stats st;
    st.count = data_.size();
    if (data_.empty()) return st;
    double sum = std::accumulate(data_.begin(), data_.end(), 0.0,
                                 [](double acc, const Student& s) { return acc + s.score(); });
    st.average = sum / static_cast<double>(st.count);
    st.highest = data_.front().score();
    st.lowest  = data_.front().score();
    for (const auto& s : data_) {
        st.highest = std::max(st.highest, s.score());
        st.lowest  = std::min(st.lowest, s.score());
        int b = static_cast<int>(s.score()) / 10 - 6;
        if (b < 0) b = 0;
        if (b > 4) b = 4;
        st.buckets[b]++;
    }
    return st;
}
