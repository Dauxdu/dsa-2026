export module sorting;

import std;
import linked_list;

namespace sorting
{

  constexpr std::size_t kCopiesPerSwap = 3;
  constexpr std::size_t kCopiesPerInsertion = 2;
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
    { return IsLess(right, left, counts); };
    for (std::size_t pairs{list.Size() - 1}; pairs > 0; --pairs)
    {
      if (list.SwapAdjacentIf(pairs, is_out_of_order) == 0)
      {
        break;
      }
    }

    std::vector<int>::iterator output{values.begin()};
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

  [[nodiscard]] std::size_t PartitionQuick(std::vector<int> &values, std::size_t begin, std::size_t end, stats &counts)
  {
    const int pivot{values[begin + (end - begin - 1) / 2]};
    ++counts.copy_count;
    std::size_t left{begin};
    std::size_t right{end};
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
      std::swap(values[left], values[right]);
      counts.copy_count += kCopiesPerSwap;
      ++left;
    }
  }

  void SortQuickRange(std::vector<int> &values, std::size_t begin, std::size_t end, stats &counts)
  {
    while (end - begin > 1)
    {
      const std::size_t split{PartitionQuick(values, begin, end, counts)};
      const std::size_t left_size{split - begin};
      const std::size_t right_size{end - split};
      if (left_size < right_size)
      {
        SortQuickRange(values, begin, split, counts);
        begin = split;
      }
      else
      {
        SortQuickRange(values, split, end, counts);
        end = split;
      }
    }
  }

  export [[nodiscard]] stats SortQuick(std::vector<int> &values)
  {
    stats counts;
    SortQuickRange(values, 0, values.size(), counts);
    return counts;
  }

} // namespace sorting
