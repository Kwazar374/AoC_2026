//
// Bartosz Satola 2026

#include <print>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <optional>
#include <array>
#include <cstdint>
#include <limits>
#include <unordered_map>
#include <utility>
#include <ranges>

// Reads the input file and stores its contents in a vector of int32_t
std::vector<int32_t> ReadInput(const std::string &FileName)
{
    std::ifstream File(FileName);

    if (!File.is_open())
    {
        throw std::runtime_error("Could not open file: " + FileName);
    }

    std::vector<int32_t> Numbers;
    int32_t Number = 0;

    while (File >> Number)
    {
        Numbers.push_back(Number);
    }

    if (!File.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    std::println("{} numbers loaded into input vector.", Numbers.size());
    return Numbers;
}

// Represents an ID and its occurrence count
struct FrequencyEntry
{
    int32_t ID = 0;
    int32_t Count = 0;
};

// Finds the three best entries according to the provided comparator
template <typename TComparator>
std::array<FrequencyEntry, 3> FindTopThree(
    const std::vector<int32_t> &Input,
    TComparator Comparator)
{ // Sort input IDs to make frequency grouping possible.
    std::vector<int32_t> SortedIDs = Input;
    std::sort(SortedIDs.begin(), SortedIDs.end());

    std::array<FrequencyEntry, 3> TopThree{};
    std::size_t EntryCount = 0;

    // Insert the candidate or replace the least preferred entry if the candidate is better
    auto ProcessGroup = [&](int32_t ID, int32_t Counter)
    {
        FrequencyEntry Candidate{ID, Counter};

        // Fill the array first
        if (EntryCount < TopThree.size())
        {
            TopThree[EntryCount++] = Candidate;
            return;
        }

        // Find the least preferred entry
        auto WorstEntry = std::max_element(
            TopThree.begin(),
            TopThree.end(),
            Comparator);

        // Replace the least preferred entry if the candidate is better
        if (Comparator(Candidate, *WorstEntry))
        {
            *WorstEntry = Candidate;
        }
    };

    // Group consecutive identical IDs and process their frequencies
    std::optional<int32_t> CurrentCountedID = std::nullopt;
    int32_t Counter = 0;

    for (const auto& ID : SortedIDs)
    {
        if (!CurrentCountedID || ID != CurrentCountedID.value())
        {
            if (CurrentCountedID)
            {
                ProcessGroup(CurrentCountedID.value(), Counter);
            }

            CurrentCountedID = ID;
            Counter = 1;
        }
        else
        {
            ++Counter;
        }
    }

    // Process the last group, if the input vector is not empty
    if (CurrentCountedID)
    {
        ProcessGroup(CurrentCountedID.value(), Counter);
    }

    return TopThree;
}

// PART 1
// Finds the three most frequent IDs
void SolvePart1(const std::vector<int32_t> &Input)
{
    const auto TopThree = FindTopThree(
        Input,
        [](const FrequencyEntry &a, const FrequencyEntry &b)
        {
            return a.Count > b.Count;
        });

    std::println();
    std::println("PART 1");

    std::println("{}: {}, {}: {}, {}: {}", TopThree[0].ID, TopThree[0].Count, TopThree[1].ID, TopThree[1].Count, TopThree[2].ID, TopThree[2].Count);

    std::println("answer: {}", TopThree[0].ID * TopThree[1].ID * TopThree[2].ID);
}

// PART 2
// Finds the three least frequent IDs.
void SolvePart2(const std::vector<int32_t> &Input)
{
    const auto BottomThree = FindTopThree(
        Input,
        [](const FrequencyEntry &a, const FrequencyEntry &b)
        {
            return a.Count < b.Count;
        });

    std::println();
    std::println("PART 2");

    std::println("{}: {}, {}: {}, {}: {}", BottomThree[0].ID, BottomThree[0].Count, BottomThree[1].ID, BottomThree[1].Count, BottomThree[2].ID, BottomThree[2].Count);

    std::println("answer: {}", BottomThree[0].ID * BottomThree[1].ID * BottomThree[2].ID);
}

///////////////////////////////////////////////////////
// Alternative shorter solution inspired by solution by @SoniaSwierz
void SolveBothParts(const std::string &FileName)
{
    std::ifstream File(FileName);

    if (!File.is_open())
    {
        throw std::runtime_error("Could not open file: " + FileName);
    }

    std::unordered_map<int32_t, int32_t> Frequencies;

    int32_t Number {};
    while (File >> Number)
    {
        ++Frequencies[Number];
    }

    if (!File.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    std::vector<std::pair<int32_t, int32_t>> FrequenciesVector(
        Frequencies.begin(),
        Frequencies.end()
    );

    std::ranges::sort(FrequenciesVector, {}, &std::pair<int32_t, int32_t>::second);

    size_t Size = FrequenciesVector.size();

    std::println("\nAlternative solution");
    std::println("PART 1: {}", FrequenciesVector[Size - 1].first * FrequenciesVector[Size - 2].first * FrequenciesVector[Size - 3].first);
    std::println("PART 2: {}", FrequenciesVector[0].first * FrequenciesVector[1].first * FrequenciesVector[2].first);
}
///////////////////////////////////////////////////////

int main()
{
    std::println("ADVENT OF CODE 2026 - DAY 1");

    const auto Input = ReadInput("input.txt");

    SolvePart1(Input);

    SolvePart2(Input);

    SolveBothParts("input.txt");

    return 0;
}