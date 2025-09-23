#include <iostream>
#include "Matrix.h"
#include "Matrix2.h"
#include "Matrix2Proxy.h"

using namespace std;

namespace otus
{
    struct pair_hash3
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };
}

int main()
{
    std::unordered_map<std::pair<int, int>, int, otus::pair_hash3> cells;

    cells[std::make_pair(1, 1)] = 4;

    int test = cells[std::make_pair(1, 1)];

    auto it = cells.find(std::make_pair(1, 1));
    if (it != cells.end())
    {
        test = it->second;
    }
    std::cout << "matrix = " << test << "\n";

    // for (const auto &row : cells)
    //{
    //     int x;
    //     int y;
    //     int v;
    //     std::tie(x, y, v) = row;
    // }

    //==================================================
    std::cout << "==================================================" << "\n";
    otus::Matrix<int, -1> m;
    std::cout << "matrix.size() 1 = " << m.size() << "\n";

    auto test_test = m[1][1];
    std::cout << "test_test = " << test_test << "\n";
    std::cout << "matrix.size() = " << m.size() << "\n";

    m[1][1] = 4;
    std::cout << "test_test 4 = " << test_test << "\n";
    std::cout << "matrix.size() 4 = " << m.size() << "\n";
    std::cout << "matrix.size() 4 = " << m[1][1] << "\n";

    int countA = 0;

    for (auto c : m)
    {
        (void)c;

        ++countA;
        std::cout << " " << countA << "\n";
    }

    return 0;
}