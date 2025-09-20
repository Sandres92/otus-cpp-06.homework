
#include <memory>
#include "Matrix2.h"

namespace otus
{
    template <typename T, T t>
    class Matrix2Proxy
    {
    private:
        std::shared_ptr<Matrix2<T, t>> originMatrix;

    public:
        class RowMatrix
        {
        private:
            std::shared_ptr<Matrix2<T, t>> originMatrix;
            int indexI = 0;

        public:
            RowMatrix(std::shared_ptr<Matrix2<T, t>> originMatrix, int indexI) : originMatrix(originMatrix), indexI(indexI)
            {
            }

            T &operator[](int j)
            {
                return originMatrix.get()->Get(indexI, j);
            }

            const T &operator[](int j) const
            {
                return originMatrix.get()->Get(indexI, j);
            }
        };

        Matrix2Proxy()
        {
            originMatrix = std::make_shared<Matrix2<T, t>>();
        }

        Matrix2Proxy(Matrix2<T, t> matrix)
        {
            originMatrix = std::make_shared(matrix);
        }

        const RowMatrix operator[](int i) const
        {
            return RowMatrix(originMatrix, i);
        }

        RowMatrix operator[](int i)
        {
            return RowMatrix(originMatrix, i);
        }
    };
}