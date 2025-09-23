#pragma once

#include <unordered_map>

#include "Matrix.h"
#include "MatrixUtility.h"

namespace otus
{
    template <typename T, T t>
    class MatrixCellProxy
    {
    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> *cells;
        T defaultValue;
        Index_t indexI = 0;
        Index_t indexJ = 0;

    public:
        MatrixCellProxy(std::unordered_map<IndexMatrix, T, otus::PairHash> *cells, const T &defaultValue, int indexI, int indexJ)
            : cells(cells), defaultValue(defaultValue), indexI(indexI), indexJ(indexJ) {}
        ~MatrixCellProxy() = default;

        MatrixCellProxy &operator=(const T &newValue)
        {
            // std::cout << "Here 1 " << "\n";
            (*cells)[std::make_pair(indexI, indexJ)] = newValue;
            return *this;
        }

        const MatrixCellProxy &operator=(const T &newValue) const
        {
            // std::cout << "Here 1 " << "\n";
            if (newValue != defaultValue)
            {
                (*cells)[std::make_pair(indexI, indexJ)] = newValue;
            }
            return *this;
        }

        operator T() const
        {
            // std::cout << "Here 2 " << "\n";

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
            // std::cout << "Here 3 " << "\n";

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
    };
}