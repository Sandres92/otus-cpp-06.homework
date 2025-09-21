#include <vector>
#include <unordered_map>
#include <cstdint>

namespace otus
{
    struct PairHash
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };

    using Index_t = int;
    using IndexMatrix = std::pair<Index_t, Index_t>;
}
namespace otus
{
    template <typename T, T t>
    class Matrix
    {
    public:
        class Cell
        {
        private:
            std::unordered_map<IndexMatrix, T, otus::PairHash> *cells;
            T defaultValue;
            Index_t indexI = 0;
            Index_t indexJ = 0;

        public:
            Cell(std::unordered_map<IndexMatrix, T, otus::PairHash> *cells, const T &defaultValue, int indexI, int indexJ)
                : cells(cells), defaultValue(defaultValue), indexI(indexI), indexJ(indexJ) {}
            ~Cell() = default;

            Cell &operator=(const T &newValue)
            {
                // std::cout << "Here 1 " << "\n";
                (*cells)[std::make_pair(indexI, indexJ)] = newValue;
                return *this;
            }

            const Cell &operator=(const T &newValue) const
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

        class RowMatrix
        {
        private:
            std::unordered_map<IndexMatrix, T, otus::PairHash> *cells;
            T defaultValue;

            Index_t indexI = 0;

        public:
            RowMatrix(std::unordered_map<IndexMatrix, T, otus::PairHash> *cells, const T &defaultValue, Index_t indexI)
                : cells(cells), defaultValue(defaultValue), indexI(indexI)
            {
            }

            ~RowMatrix() = default;

            const Cell operator[](Index_t j) const
            {
                // std::cout << "Here 1 " << "\n";

                return Matrix::Cell(cells, defaultValue, indexI, j);
            }

            Cell operator[](Index_t j)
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

                return Matrix::Cell(cells, defaultValue, indexI, j);
            }
        };

        size_t size() const noexcept
        {
            return cells.size();
        }

        const RowMatrix operator[](Index_t i) const
        {
            return Matrix::RowMatrix(&cells, defaultValue, i);
        }

        RowMatrix operator[](Index_t i)
        {
            return Matrix::RowMatrix(&cells, defaultValue, i);
        }

    private:
        std::unordered_map<IndexMatrix, T, otus::PairHash> cells;
        T defaultValue = t;
    };

} // namespace otus
