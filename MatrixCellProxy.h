#pragma once

#include <unordered_map>

#include "Matrix.h"
#include "MatrixUtility.h"

namespace otus
{
    /**
     * @brief Proxy class for cell of matrix
     *
     * Proxy class foe cell of matrix for access to elemrnt matrix via [][]
     *
     */
    template <typename T, T t>
    class MatrixCellProxy
    {
    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> *cells;
        const T *defaultValue = nullptr;
        Index_t indexI = 0;
        Index_t indexJ = 0;

    public:
        MatrixCellProxy(std::unordered_map<IndexMatrix, T, otus::PairHash> *cells, const T *defaultValue, int indexI, int indexJ)
            : cells(cells), defaultValue(defaultValue), indexI(indexI), indexJ(indexJ) {}
        ~MatrixCellProxy() = default;

        MatrixCellProxy &operator=(const T &newValue)
        {
            if (newValue != *defaultValue)
            {
                // std::cout << "Here 1 " << "\n";
                (*cells)[std::make_pair(indexI, indexJ)] = newValue;
            }
            return *this;
        }

        const MatrixCellProxy &operator=(const T &newValue) const
        {
            // std::cout << "Here 1 " << "\n";
            if (newValue != *defaultValue)
            {
                (*cells)[std::make_pair(indexI, indexJ)] = newValue;
            }
            return *this;
        }

        operator T() const
        {
            auto it = (*cells).find(std::make_pair(indexI, indexJ));
            if (it != (*cells).end())
            {
                return it->second;
            }
            else
            {
                return defaultValue;
            }
        }

        operator T()
        {
            auto it = (*cells).find(std::make_pair(indexI, indexJ));
            if (it != (*cells).end())
            {
                return it->second;
            }
            else
            {
                return *defaultValue;
            }
        }
    };
}