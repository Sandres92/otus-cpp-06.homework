#pragma once

#include <unordered_map>
#include <cstdint>
#include <memory>

#include "MatrixUtility.h"
#include "MatrixCellProxy.h"
#include "MatrixRowProxy.h"
#include "MatrixIterator.h"

namespace otus
{
    template <typename T, T t>
    class MatrixRowProxy;
    template <typename T, T t>
    class MatrixCellProxy;
    template <typename T, typename It>
    class MatrixIterator;

    template <typename T, T t>
    class Matrix
    {
        // static_assert(std::is_copy_constructible_v<T>, "Matrix value type must be copy constructible");
        // static_assert(std::is_move_constructible_v<T>, "Matrix value type must be move constructible");
        // static_assert(!std::is_pointer_v<T>, "Matrix not support pointers.");

    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> cells;
        T defaultValue = t;

    public:
        class MatrixRowProxy<T, t>;
        class MatrixCellProxy<T, t>;
        class MatrixIterator<T, decltype(cells.begin())>;
        class MatrixIterator<T, decltype(cells.end())>;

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

        MatrixIterator<T, decltype(cells.begin())> begin() noexcept
        {
            MatrixIterator<T, decltype(cells.begin())> it(cells.begin());
            return it;
        }

        MatrixIterator<T, decltype(cells.begin())> end() noexcept
        {
            MatrixIterator<T, decltype(cells.begin())> it(cells.end());
            return it;
        }
    };

} // namespace otus
