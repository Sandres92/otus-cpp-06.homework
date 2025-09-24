#define BOOST_TEST_MODULE test_version

#include <iostream>

#include "lib.h"
#include <boost/test/unit_test.hpp>

#include "Matrix.h"

BOOST_AUTO_TEST_SUITE(test_editor)

BOOST_AUTO_TEST_CASE(test_valid_version)
{
    BOOST_CHECK(version() > 0);
}

BOOST_AUTO_TEST_CASE(test_valid_sum)
{
    BOOST_CHECK(1 + 1 == 2);
}

BOOST_AUTO_TEST_CASE(test_matrix_1)
{
    otus::Matrix<int, 0> matrix;
    BOOST_CHECK(matrix[0][0] == 0 && matrix[1][1] == 0 && matrix[100][100] == 0);
}

BOOST_AUTO_TEST_CASE(test_matrix_2)
{
    otus::Matrix<int, 0> matrix;
    matrix[0][0] = 1;
    matrix[1][1] = 2;

    BOOST_CHECK(matrix[0][0] == 1 && matrix[1][1] == 2 && matrix[100][100] == 0);
}

BOOST_AUTO_TEST_CASE(test_matrix_3)
{
    otus::Matrix<int, 0> matrix;
    matrix[0][0] = 0;
    matrix[1][1] = 0;
    matrix[3][3] = 0;
    matrix[8][2] = 0;
    BOOST_CHECK(matrix.size() == 0);
}

BOOST_AUTO_TEST_CASE(test_matrix_4)
{
    otus::Matrix<int, 0> matrix;
    matrix[0][0] = 1;
    matrix[1][1] = 2;
    matrix[3][3] = 2;
    matrix[8][2] = 0;
    BOOST_CHECK(matrix.size() == 3);
}

BOOST_AUTO_TEST_CASE(test_matrix_5)
{
    otus::Matrix<int, 0> matrix;
    matrix[0][0] = 1;

    auto it = matrix.begin();
    int x;
    int y;
    int v;
    std::tie(x, y, v) = *it;

    BOOST_CHECK(x == 0 && y == 0 && v == 1);
}

BOOST_AUTO_TEST_CASE(test_matrix_6)
{
    otus::Matrix<int, 0> matrix;
    matrix[0][0] = 0;

    auto itBegin = matrix.begin();
    auto itEnd = matrix.end();
    if (itBegin == matrix.end())
    {
    }

    BOOST_CHECK(itBegin == matrix.end());
}

BOOST_AUTO_TEST_SUITE_END()