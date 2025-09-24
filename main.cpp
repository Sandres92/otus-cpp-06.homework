#include <iostream>
#include <cassert>

#include "Matrix.h"

using namespace std;

#define SIZE_MATRIX 9

/**
 * @brief Example function
 *
 * Execution of all Example function of homework
 *
 */
void Example()
{
    // бесконечная матрица int заполнена значениями -1
    otus::Matrix<int, -1> matrix;
    assert(matrix.size() == 0); // все ячейки свободны
    auto a = matrix[0][0];
    assert(a == -1);
    assert(matrix.size() == 0);
    matrix[100][100] = 314;
    assert(matrix[100][100] == 314);
    assert(matrix.size() == 1);
    // выведется одна строка
    // 100100314
    for (auto c : matrix)
    {
        int x;
        int y;
        int v;
        std::tie(x, y, v) = c;
        std::cout << x << y << v << std::endl;
    }
}

/**
 * @brief Homework function
 *
 * Execution of Homework tasks
 *
 */
void Homework()
{
    otus::Matrix<int, 0> matrix;
    for (int i = 0; i != (SIZE_MATRIX + 1); ++i)
    {
        matrix[i][i] = i;
        matrix[i][SIZE_MATRIX - i] = i;
    }

    for (int i = 1; i != SIZE_MATRIX; ++i)
    {
        for (int j = 1; j != SIZE_MATRIX; ++j)
        {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << "\n";
    }
    std::cout << matrix.size() << "\n";
    for (auto c : matrix)
    {
        int x;
        int y;
        int v;
        std::tie(x, y, v) = c;
        std::cout << "value = " << v << " position (" << x << "," << y << ")" << std::endl;
    }
}

/**
 * @brief Entry point
 *
 * Execution of the program
 * starts here.
 *
 * @return Program exit status
 */
int main()
{
    Example();
    std::cout << "\n";
    Homework();

    return 0;
}