import std;
import sorting;

constexpr int kSeed = 2026;
#if defined(_OPENMP)
constexpr int kThreadCount = 16;
#endif
constexpr int kRandomTrials = 100;
constexpr std::array kSizes{1000, 2000, 3000, 4000, 5000, 6000,
                            7000, 8000, 9000, 10000, 25000, 50000};

struct Algorithm
{
  std::string_view name;
  sorting::stats (*sort)(std::vector<int> &);
};

constexpr std::array kAlgorithms{
    Algorithm{"bubble", sorting::SortBubble},
    Algorithm{"shell", sorting::SortShell},
    Algorithm{"quick", sorting::SortQuick},
};

constexpr int kAscendingTrial = kRandomTrials;
constexpr int kDescendingTrial = kAscendingTrial + 1;
constexpr int kTrialCount = kDescendingTrial + 1;

using Inputs = std::array<std::vector<int>, kTrialCount>;
using Counts = std::array<sorting::stats, kAlgorithms.size()>;

struct Measurement
{
  std::string_view order;
  std::span<const Counts> trials;
};

Inputs MakeInputs(int size)
{
  std::seed_seq sequence{kSeed, size};
  std::mt19937 engine{sequence};
  std::uniform_int_distribution<int> random_value{
      std::numeric_limits<int>::min(), std::numeric_limits<int>::max()};

  Inputs inputs;
  for (std::vector<int> &input : std::span{inputs}.first(kRandomTrials))
  {
    input.resize(static_cast<std::size_t>(size));
    for (int &value : input)
    {
      value = random_value(engine);
    }
  }

  for (int i = 0; i < size; ++i)
  {
    inputs[kAscendingTrial].push_back(i);
    inputs[kDescendingTrial].push_back(size - 1 - i);
  }
  return inputs;
}

Counts MeasureSorts(const std::vector<int> &input)
{
  Counts counts{};
  for (std::size_t i{0}; i < kAlgorithms.size(); ++i)
  {
    std::vector<int> values{input};
    counts[i] = kAlgorithms[i].sort(values);
  }
  return counts;
}

void PrintMeasurements(int size, const Measurement &measurement)
{
  const double divisor{static_cast<double>(measurement.trials.size())};
  for (std::size_t i{0}; i < kAlgorithms.size(); ++i)
  {
    double comparisons = 0;
    double copies = 0;
    for (const Counts &counts : measurement.trials)
    {
      comparisons += static_cast<double>(counts[i].comparison_count);
      copies += static_cast<double>(counts[i].copy_count);
    }
    std::println(
        "{{\"size\":{},\"algorithm\":\"{}\",\"input_order\":\"{}\","
        "\"samples\":{},\"comparison_count\":{:.2f},\"copy_count\":{:.2f}}}",
        size, kAlgorithms[i].name, measurement.order, measurement.trials.size(),
        comparisons / divisor, copies / divisor);
  }
}

void RunExperiment(int size)
{
  const Inputs inputs{MakeInputs(size)};
  std::array<Counts, kTrialCount> counts{};
#if defined(_OPENMP)
#pragma omp parallel for schedule(static) num_threads(kThreadCount)
#endif
  for (int trial = 0; trial < kTrialCount; ++trial)
  {
    const std::size_t index{static_cast<std::size_t>(trial)};
    counts[index] = MeasureSorts(inputs[index]);
  }

  const std::span<const Counts> trials{counts};
  const std::array measurements{
      Measurement{"random", trials.first(kRandomTrials)},
      Measurement{"ascending", trials.subspan(kAscendingTrial, 1)},
      Measurement{"descending", trials.subspan(kDescendingTrial, 1)},
  };
  for (const Measurement &measurement : measurements)
  {
    PrintMeasurements(size, measurement);
  }
  // Flushes every C output stream, so redirected output shows the progress.
  std::fflush(nullptr);
}

int main()
{
  for (const int size : kSizes)
  {
    RunExperiment(size);
  }
}
