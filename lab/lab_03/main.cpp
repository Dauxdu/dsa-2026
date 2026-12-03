import std;
import sorting;

constexpr int seed{2026};
#ifdef _OPENMP
constexpr int threadCount{16};
#endif
constexpr int randomTrials{100};
constexpr int ascendingTrial{randomTrials};
constexpr int descendingTrial{randomTrials + 1};
constexpr int trialCount{randomTrials + 2};
constexpr std::array sizes{1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000};

struct Algorithm
{
    std::string_view name;
    sorting::stats (*sort)(std::vector<int> &);
};

constexpr std::array algorithms{
    Algorithm{"bubble", sorting::sortBubble},
    Algorithm{"shell", sorting::sortShell},
    Algorithm{"quick", sorting::sortQuick},
};

using Inputs = std::array<std::vector<int>, trialCount>;
using Counts = std::array<sorting::stats, algorithms.size()>;

Inputs makeInputs(int size)
{
    std::seed_seq sequence{seed, size};
    std::mt19937 engine{sequence};
    std::uniform_int_distribution<int> randomValue{std::numeric_limits<int>::min(),
                                                   std::numeric_limits<int>::max()};

    Inputs inputs;
    for (std::vector<int> &input : std::span{inputs}.first(randomTrials))
    {
        input.resize(static_cast<std::size_t>(size));
        for (int &value : input)
        {
            value = randomValue(engine);
        }
    }

    for (int i{0}; i < size; ++i)
    {
        inputs[ascendingTrial].push_back(i);
        inputs[descendingTrial].push_back(size - 1 - i);
    }
    return inputs;
}

Counts measureSorts(const std::vector<int> &input)
{
    Counts counts{};
    for (std::size_t i{0}; i < algorithms.size(); ++i)
    {
        std::vector<int> values{input};
        counts[i] = algorithms[i].sort(values);
    }
    return counts;
}

void printMeasurements(int size, std::string_view order, std::span<const Counts> trials)
{
    const double divisor{static_cast<double>(trials.size())};
    for (std::size_t i{0}; i < algorithms.size(); ++i)
    {
        double comparisons{0};
        double copies{0};
        for (const Counts &counts : trials)
        {
            comparisons += static_cast<double>(counts[i].comparison_count);
            copies += static_cast<double>(counts[i].copy_count);
        }
        std::println("{{\"size\":{},\"algorithm\":\"{}\",\"input_order\":\"{}\","
                     "\"samples\":{},\"comparison_count\":{:.2f},\"copy_count\":{:.2f}}}",
                     size, algorithms[i].name, order, trials.size(),
                     comparisons / divisor, copies / divisor);
    }
}

void runExperiment(int size)
{
    const Inputs inputs{makeInputs(size)};
    std::array<Counts, trialCount> counts{};
#ifdef _OPENMP
#pragma omp parallel for schedule(static) num_threads(threadCount)
#endif
    for (int trial = 0; trial < trialCount; ++trial)
    {
        const auto index{static_cast<std::size_t>(trial)};
        counts[index] = measureSorts(inputs[index]);
    }

    const std::span<const Counts> trials{counts};
    printMeasurements(size, "random", trials.first(randomTrials));
    printMeasurements(size, "ascending", trials.subspan(ascendingTrial, 1));
    printMeasurements(size, "descending", trials.subspan(descendingTrial, 1));
    std::cout.flush();
}

int main()
{
    for (const int size : sizes)
    {
        runExperiment(size);
    }
}
