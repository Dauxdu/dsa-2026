export module sorting;

import std;
import linked_list;

namespace sorting
{
    export struct stats
    {
        std::size_t comparison_count{0};
        std::size_t copy_count{0};
    };

    [[nodiscard]] bool isLess(const int &left, const int &right, stats &counts)
    {
        ++counts.comparison_count;
        return left < right;
    }

    void exchangeValues(int &left, int &right, stats &counts)
    {
        std::swap(left, right);
        counts.copy_count += 3;
    }

    export [[nodiscard]] stats sortBubble(std::vector<int> &values)
    {
        stats counts;
        if (values.size() < 2)
        {
            return counts;
        }
        LinkedList<int> list;
        for (const int &value : values)
        {
            list.PushTail(value);
        }
        for (std::size_t pairs{list.Size() - 1}; pairs > 0; --pairs)
        {
            counts.comparison_count += pairs;
            if (!list.swapAdjacentIf(pairs, std::greater<>{}))
            {
                break;
            }
        }

        auto output{values.begin()};
        list.forEachElement([&output](const int &value)
                            { *output++ = value; });
        counts.copy_count += 2 * values.size();
        return counts;
    }

    export [[nodiscard]] stats sortShell(std::vector<int> &values)
    {
        stats counts;
        for (std::size_t gap{values.size() / 2}; gap > 0; gap /= 2)
        {
            for (std::size_t i{gap}; i < values.size(); ++i)
            {
                const int value{values[i]};
                std::size_t position{i};
                while (position >= gap && isLess(value, values[position - gap], counts))
                {
                    values[position] = values[position - gap];
                    ++counts.copy_count;
                    position -= gap;
                }
                values[position] = value;
                counts.copy_count += 2;
            }
        }
        return counts;
    }

    [[nodiscard]] std::size_t partitionQuick(std::span<int> values, stats &counts)
    {
        const int pivot{values[(values.size() - 1) / 2]};
        ++counts.copy_count;
        std::size_t left{0};
        std::size_t right{values.size()};
        while (true)
        {
            while (isLess(values[left], pivot, counts))
            {
                ++left;
            }
            do
            {
                --right;
            } while (isLess(pivot, values[right], counts));
            if (left >= right)
            {
                return right + 1;
            }
            exchangeValues(values[left], values[right], counts);
            ++left;
        }
    }

    void sortQuickRange(std::span<int> values, stats &counts)
    {
        while (values.size() > 1)
        {
            const std::size_t split{partitionQuick(values, counts)};
            const std::span<int> left{values.first(split)};
            const std::span<int> right{values.subspan(split)};
            // Recurse on the smaller half to limit stack depth.
            if (left.size() < right.size())
            {
                sortQuickRange(left, counts);
                values = right;
            }
            else
            {
                sortQuickRange(right, counts);
                values = left;
            }
        }
    }

    export [[nodiscard]] stats sortQuick(std::vector<int> &values)
    {
        stats counts;
        sortQuickRange(std::span<int>{values}, counts);
        return counts;
    }

} // namespace
