#pragma once

#include <vector>
#include <unordered_map>
#include <cstdint>

namespace otus
{
    struct pair_hash2
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };
}

namespace otus
{
    template <typename T, T t>
    class Matrix2
    {
    private:
        std::unordered_map<std::pair<int, int>, T, otus::pair_hash2> cells;
        T defaultValue = t;

    public:
        Matrix2() = default;

        size_t size() const noexcept
        {
            return cells.size();
        }

        const T &Get(int i, int j) const
        {
            auto it = cells.find(std::make_pair(i, j));
            if (it != cells.end())
            {
                return it->second;
            }
            else
            {
                return defaultValue;
            }
        }

        T &Get(int i, int j)
        {
            auto it = cells.find(std::make_pair(i, j));
            if (it != cells.end())
            {
                return it->second;
            }
            else
            {
                return defaultValue;
            }
        }

        void Set(int i, int j, T newValue)
        {
            cells[std::make_pair(i, j)] = newValue;
        }
    };
}