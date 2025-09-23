#pragma once

#include <unordered_map>
#include <cstdint>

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
    };

} // namespace otus
