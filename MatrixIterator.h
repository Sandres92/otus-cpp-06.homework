
#pragma once

#include "Matrix.h"
#include "MatrixUtility.h"

namespace otus
{
    template <typename T, typename It>
    class MatrixIterator
    {
    private:
        It curr;

    public:
        MatrixIterator() : curr(nullptr) {}

        MatrixIterator(It it) : curr(it) {}

        ~MatrixIterator() = default;

        bool operator==(const MatrixIterator &it) const { return (curr == it.curr); }

        bool operator!=(const MatrixIterator &it) const { return (curr != it.curr); }

        MatrixIterator &operator++()
        {
            ++(this->curr);
            return *this;
        }

        MatrixIterator operator++(int)
        {
            MatrixIterator temp = *this;
            this->operator++();
            return temp;
        }

        MatrixIterator &operator+(int n)
        {
            for (int i = 0; i < n; i++)
            {
                ++(*this);
            }
            return *this;
        }

        // std::tuple<Index_t, Index_t, T> *operator->()
        //{
        //     return std::tuple<Index_t, Index_t, T>(
        //         curr->first.first,
        //         curr->first.second,
        //         curr->second);
        // }

        auto operator*() const
        {
            return std::tuple<Index_t, Index_t, T>(
                curr->first.first,
                curr->first.second,
                curr->second);
        }

        auto operator->() const
        {
            return std::make_shared<std::tuple<Index_t, Index_t, T>>(
                curr->first.first,
                curr->first.second,
                curr->second);
        }
    };
}