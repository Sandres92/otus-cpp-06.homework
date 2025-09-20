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

    otus::Matrix2<int, -1> matrix;
    matrix.Set(-1, -1, 5);

    int test2 = matrix.Get(1, 1);
    int test22 = matrix.Get(-1, -1);

    std::cout << "matrix2 = " << test2 << " , " << test22 << "\n";

    otus::Matrix2Proxy<int, -1> mProxy;
    int testProxy = mProxy[1][2];
    std::cout << "testProxy = " << testProxy << "\n";

    otus::Matrix<int, -1> m;
    int test_test = m[1][1];
    std::cout << "test_test = " << test_test << "\n";

    m[2][2] = 5;
    int test_test_2_2 = m[2][2];
    std::cout << "test_test_2_2 = " << test_test_2_2 << "\n";

    return 0;
}