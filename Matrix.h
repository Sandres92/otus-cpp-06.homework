#include <vector>
#include <unordered_map>
#include <cstdint>

namespace otus
{
    struct pair_hash
    {
        template <class T1, class T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };
}
namespace otus
{
    template <typename T, T t>
    class Matrix
    {
    private:
        std::unordered_map<std::pair<int, int>, T, otus::pair_hash> cells;
        T defaultValue = t;

    public:
        class RowMatrix
        {
        private:
            std::unordered_map<std::pair<int, int>, T, otus::pair_hash> *cellsInRow;
            T defaultValueInRow;

            int indexI = 0;

        public:
            RowMatrix(std::unordered_map<std::pair<int, int>, T, otus::pair_hash> *cells, const T &defaultValue, int indexI)
                : cellsInRow(cells), defaultValueInRow(defaultValue), indexI(indexI)
            {
            }

            ~RowMatrix() = default;

            const T &operator[](int j) const
            {
                auto it = (*cellsInRow).find(std::make_pair(indexI, j));
                if (it != (*cellsInRow).end())
                {
                    return it->second;
                }
                else
                {
                    return defaultValueInRow;
                }
            }

            T &operator[](int j)
            {
                // auto it = (*cellsInRow).find(std::make_pair(indexI, j));
                // if (it != (*cellsInRow).end())
                //{
                //     return it->second;
                // }
                // else
                //{
                //     return defaultValueInRow;
                // }
                return (*cellsInRow)[std::make_pair(indexI, j)];
            }
        };

        size_t size() const noexcept
        {
            return cells.size();
        }

        RowMatrix operator[](int i)
        {
            return Matrix::RowMatrix(&cells, defaultValue, i);
        }
    };

} // namespace otus
