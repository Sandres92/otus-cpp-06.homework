#pragma once

#include <unordered_map>
#include <cstdint>
#include <memory>

#include "MatrixUtility.h"
#include "MatrixCellProxy.h"
#include "MatrixRowProxy.h"

namespace otus
{
    template <typename T, T t>
    class MatrixRowProxy;
    template <typename T, T t>
    class MatrixCellProxy;

    template <typename T, T t>
    class Matrix
    {
    public:
        class MatrixRowProxy<T, t>;
        class MatrixCellProxy<T, t>;

    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> cells;
        T defaultValue = t;

    public:
        size_t size() const noexcept
        {
            return cells.size();
        }

        const MatrixRowProxy<T, t> operator[](Index_t i) const
        {
            return MatrixRowProxy<T, t>(&cells, defaultValue, i);
        }

        MatrixRowProxy<T, t> operator[](Index_t i)
        {
            return MatrixRowProxy<T, t>(&cells, defaultValue, i);
        }

        template <typename It>
        class Iterator
        {
        private:
            It curr;

        public:
            Iterator() : curr(nullptr) {}

            Iterator(It it) : curr(it) {}

            ~Iterator() = default;

            bool operator==(Iterator &it) const { return (curr == it.curr); }

            bool operator!=(Iterator &it) const { return (curr != it.curr); }

            Iterator &operator++()
            {
                ++(this->curr);
                return *this;
            }

            Iterator operator++(int)
            {
                Iterator temp = *this;
                this->operator++();
                return temp;
            }

            Iterator &operator+(int n)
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

        Iterator<decltype(cells.begin())> begin() noexcept
        {
            Iterator<decltype(cells.begin())> it(cells.begin());
            return it;
        }

        Iterator<decltype(cells.end())> end() noexcept
        {
            Iterator<decltype(cells.end())> it(cells.end());
            return it;
        }
    };

} // namespace otus
