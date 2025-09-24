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

    /**
     * @brief Infinity Matrix
     *
     * Infinity Matrix class of type dato of T and default value t
     *
     */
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
        /**
         * @brief Take the number not dafault values
         *
         * @return not dafault values
         *
         */
        size_t size() const noexcept
        {
            return cells.size();
        }

        /**
         * @brief Proxy function fo access to Matrix data via m[][] format
         *
         * @param <in> Index_t i is row matrix
         * @param <in> canvasView. Class for drawing
         *
         * @return Proxy calass for [][] mecanic
         *
         */
        MatrixRowProxy<T, t> operator[](Index_t i)
        {
            return MatrixRowProxy<T, t>(&cells, &defaultValue, i);
        }

        /**
         * @brief Proxy function fo access to Matrix data via m[][] format. Const version
         *
         * @param <in> Index_t i is row matrix
         * @param <in> canvasView. Class for drawing
         *
         * @return Proxy calass for [][] mecanic
         *
         */
        const MatrixRowProxy<T, t> operator[](Index_t i) const
        {
            return MatrixRowProxy<T, t>(&cells, &defaultValue, i);
        }

        /**
         * @brief Iterator of matrix
         *
         *
         * @return iterator on begin
         *
         */
        MatrixIterator<T, decltype(cells.begin())> begin() noexcept
        {
            MatrixIterator<T, decltype(cells.begin())> it(cells.begin());
            return it;
        }

        /**
         * @brief Iterator of matrix
         *
         *
         * @return iterator on end
         *
         */
        MatrixIterator<T, decltype(cells.begin())> end() noexcept
        {
            MatrixIterator<T, decltype(cells.begin())> it(cells.end());
            return it;
        }

        /**
         * @brief Const Iterator of matrix
         *
         *
         * @return iterator on cbegin
         *
         */
        MatrixIterator<T, decltype(cells.cbegin())> cbegin() noexcept
        {
            MatrixIterator<T, decltype(cells.cbegin())> it(cells.cbegin());
            return it;
        }

        /**
         * @brief Const Iterator of matrix
         *
         *
         * @return iterator on cend
         *
         */
        MatrixIterator<T, decltype(cells.cbegin())> cend() noexcept
        {
            MatrixIterator<T, decltype(cells.cbegin())> it(cells.cend());
            return it;
        }
    };

} // namespace otus
