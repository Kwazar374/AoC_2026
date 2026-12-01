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

// READ INPUT
std::vector<int32_t> ReadInput(const std::string& FileName)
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

// SOLVE PART 1
// Identify three most common ID in the input vectors
void SolvePart1(const std::vector<int32_t>& Input)
{
    std::vector<int32_t> SortedIDs = Input;

    std::sort(SortedIDs.begin(), SortedIDs.end());

    struct FrequencyEntry
    {
        int32_t ID = 0;
        int32_t Count = 0;
    };

    std::array<FrequencyEntry, 3> TopThree {};

    auto ProcessGroup = [&TopThree](int32_t ID, int32_t Counter)
    {
        auto MinEntry = std::min_element(
            TopThree.begin(),
            TopThree.end(),
            [](const FrequencyEntry& a, const FrequencyEntry& b)
            {
                return a.Count < b.Count;
            }
        );

        if (Counter > MinEntry->Count)
        {
            *MinEntry = FrequencyEntry{ID, Counter};
        }
    };

    int32_t Counter = 1;
    std::optional<int32_t> CurrentCountedID = std::nullopt;
    int32_t LastID;
    for (auto ID : SortedIDs)
    {
        if (ID == CurrentCountedID)
        {
            ++Counter;
        }
        else {
            if (CurrentCountedID == std::nullopt)
            {
                CurrentCountedID = ID;
            }
            else {
                ProcessGroup(CurrentCountedID.value(), Counter);
                LastID = CurrentCountedID.value();
                CurrentCountedID = ID;
                Counter = 1;
            }
        }
    }
    if (CurrentCountedID.has_value())
    {
        ProcessGroup(CurrentCountedID.value(), Counter);
    }
    

    std::println();
    std::println("PART 1");

    std::println("{}: {}, {}: {}, {}: {}", TopThree[0].ID, TopThree[0].Count, TopThree[1].ID, TopThree[1].Count, TopThree[2].ID, TopThree[2].Count);

    std::println("answer: {}", TopThree[0].ID * TopThree[1].ID * TopThree[2].ID);
}

// SOLVE PART 2
void SolvePart2(const std::vector<int32_t>& Input)
{
    std::vector<int32_t> SortedIDs = Input;

    std::sort(SortedIDs.begin(), SortedIDs.end());

    struct FrequencyEntry
    {
        int32_t ID = 0;
        int32_t Count = std::numeric_limits<int32_t>::max();;
    };

    std::array<FrequencyEntry, 3> BottomThree {};

    auto ProcessGroup = [&BottomThree](int32_t ID, int32_t Counter)
    {
        auto MaxEntry = std::min_element(
            BottomThree.begin(),
            BottomThree.end(),
            [](const FrequencyEntry& a, const FrequencyEntry& b)
            {
                return a.Count > b.Count;
            }
        );

        if (Counter < MaxEntry->Count)
        {
            *MaxEntry = FrequencyEntry{ID, Counter};
        }
    };

    int32_t Counter = 1;
    std::optional<int32_t> CurrentCountedID = std::nullopt;
    int32_t LastID;
    for (auto ID : SortedIDs)
    {
        if (ID == CurrentCountedID)
        {
            ++Counter;
        }
        else {
            if (CurrentCountedID == std::nullopt)
            {
                CurrentCountedID = ID;
            }
            else {
                ProcessGroup(CurrentCountedID.value(), Counter);
                LastID = CurrentCountedID.value();
                CurrentCountedID = ID;
                Counter = 1;
            }
        }
    }
    if (CurrentCountedID.has_value())
    {
        ProcessGroup(CurrentCountedID.value(), Counter);
    }
    

    std::println();
    std::println("PART 2");

    std::println("{}: {}, {}: {}, {}: {}", BottomThree[0].ID, BottomThree[0].Count, BottomThree[1].ID, BottomThree[1].Count, BottomThree[2].ID, BottomThree[2].Count);

    std::println("answer: {}", BottomThree[0].ID * BottomThree[1].ID * BottomThree[2].ID);
}

///////////////////////////////////////////////////////
///////////////////////////////////////////////////////

int main()
{
    std::println("ADVENT OF CODE 2026 - DAY 1");

    const auto Input = ReadInput("input.txt");
    
    SolvePart1(Input);

    SolvePart2(Input);

    return 0;
}