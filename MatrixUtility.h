#pragma once

#include <iostream>
#include <cstdint>

namespace otus
{
    /**
     * @brief Hash struct for std::unordered_map
     *
     */
    struct PairHash
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };

    using Index_t = int;
    using IndexMatrix = std::pair<Index_t, Index_t>;
}