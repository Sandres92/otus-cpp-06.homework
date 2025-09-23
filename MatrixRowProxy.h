#pragma once

#include "Matrix.h"
#include "MatrixUtility.h"
#include "MatrixCellProxy.h"

namespace otus
{
    template <typename T, T t>
    class MatrixCellProxy;

    template <typename T, T t>
    class MatrixRowProxy
    {
    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> *cells;
        T defaultValue;

        Index_t indexI = 0;

    public:
        MatrixRowProxy(std::unordered_map<IndexMatrix, T, otus::PairHash> *cells, const T &defaultValue, Index_t indexI)
            : cells(cells), defaultValue(defaultValue), indexI(indexI)
        {
        }

        ~MatrixRowProxy() = default;

        const MatrixCellProxy<T, t> operator[](Index_t j) const
        {
            // std::cout << "Here 1 " << "\n";

            return MatrixCellProxy<T, t>(cells, defaultValue, indexI, j);
        }

        MatrixCellProxy<T, t> operator[](Index_t j)
        {
            // std::cout << "Here 2 " << "\n";
            //  auto it = (*cellsInRow).find(std::make_pair(indexI, j));
            //  if (it != (*cellsInRow).end())
            //{
            //      return it->second;
            //  }
            //  else
            //{
            //      return defaultValueInRow;
            //  }
            //  return (*cellsInRow)[std::make_pair(indexI, j)] = defaultValueInRow;

            return MatrixCellProxy<T, t>(cells, defaultValue, indexI, j);
        }
    };
}