export module sorting;

import std;
import linked_list;

namespace sorting
{

  // The assignment counts one std::swap as three copies.
  constexpr std::size_t kCopiesPerSwap = 3;
  // Saving an element before an insertion and putting it back afterwards.
  constexpr std::size_t kCopiesPerInsertion = 2;
  // Copying an element into the linked list and back into the vector.
  constexpr std::size_t kCopiesPerElementTransfer = 2;

  export struct stats
  {
    std::size_t comparison_count{0};
    std::size_t copy_count{0};
  };

  [[nodiscard]] bool IsLess(int left, int right, stats &counts)
  {
    ++counts.comparison_count;
    return left < right;
  }

  void ExchangeValues(int &left, int &right, stats &counts)
  {
    std::swap(left, right);
    counts.copy_count += kCopiesPerSwap;
  }

  export [[nodiscard]] stats SortBubble(std::vector<int> &values)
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
    const auto is_out_of_order = [&counts](const int &left, const int &right)
    {
      return IsLess(right, left, counts);
    };
    for (std::size_t pairs{list.Size() - 1}; pairs > 0; --pairs)
    {
      if (list.SwapAdjacentIf(pairs, is_out_of_order) == 0)
      {
        break;
      }
    }

    auto output{values.begin()};
    list.ForEachElement([&output](const int &value)
                        { *output++ = value; });
    counts.copy_count += kCopiesPerElementTransfer * values.size();
    return counts;
  }

  export [[nodiscard]] stats SortShell(std::vector<int> &values)
  {
    stats counts;
    for (std::size_t gap{values.size() / 2}; gap > 0; gap /= 2)
    {
      for (std::size_t i{gap}; i < values.size(); ++i)
      {
        const int value{values[i]};
        std::size_t position{i};
        while (position >= gap && IsLess(value, values[position - gap], counts))
        {
          values[position] = values[position - gap];
          ++counts.copy_count;
          position -= gap;
        }
        values[position] = value;
        counts.copy_count += kCopiesPerInsertion;
      }
    }
    return counts;
  }

  [[nodiscard]] std::size_t PartitionQuick(std::span<int> values, stats &counts)
  {
    const int pivot{values[(values.size() - 1) / 2]};
    ++counts.copy_count;
    std::size_t left{0};
    std::size_t right{values.size()};
    while (true)
    {
      while (IsLess(values[left], pivot, counts))
      {
        ++left;
      }
      do
      {
        --right;
      } while (IsLess(pivot, values[right], counts));
      if (left >= right)
      {
        return right + 1;
      }
      ExchangeValues(values[left], values[right], counts);
      ++left;
    }
  }

  void SortQuickRange(std::span<int> values, stats &counts)
  {
    while (values.size() > 1)
    {
      const std::size_t split{PartitionQuick(values, counts)};
      const std::span<int> left{values.first(split)};
      const std::span<int> right{values.subspan(split)};
      if (left.size() < right.size())
      {
        SortQuickRange(left, counts);
        values = right;
      }
      else
      {
        SortQuickRange(right, counts);
        values = left;
      }
    }
  }

  export [[nodiscard]] stats SortQuick(std::vector<int> &values)
  {
    stats counts;
    SortQuickRange(std::span<int>{values}, counts);
    return counts;
  }

} // namespace sorting
