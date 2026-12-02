//
// Bartosz Satola 2026

#include <print>
#include <fstream>
#include <string>
#include <string_view>
#include <stdexcept>
#include <algorithm>
#include <cstdint>
#include <cstddef>

// Reads the input file and returns its contents as a string
std::string ReadInput(const std::string &FileName)
{
    std::ifstream File(FileName);

    if (!File.is_open())
    {
        throw std::runtime_error("Could not open File: " + FileName);
    }

    std::string Instructions;
    if (!std::getline(File, Instructions))
    {
        throw std::runtime_error("Could not read input file: " + FileName);
    }

    return Instructions;
}

// Calculates the total distance travelled between consecutive waypoints
int32_t CalculateDistance(std::string_view Input)
{
    constexpr std::string_view Waypoints{"roygbv"};

    std::size_t CurrentPosition{};
    int32_t TotalDistance{};

    // Process each requested destination
    for (const char NextDestination : Input)
    {
        // Find next destination
        std::size_t Destination = Waypoints.find(NextDestination);

        if (Destination == std::string_view::npos)
        {
            throw std::runtime_error("Invalid waypoint: " + std::string(1, NextDestination));
        }

        // Calculate the clockwise distance, including a full cycle when necessary
        TotalDistance += (
            Destination > CurrentPosition ? Destination - CurrentPosition : Waypoints.size() - CurrentPosition + Destination
        );

        CurrentPosition = Destination;
    }

    return TotalDistance;
}

// Rearranges the program according to the specified waypoint order
void RearrangeProgram(std::string &Input)
{
    constexpr std::string_view Order{"rvbgyo"};

    // Validate all characters before sorting
    for (const char Character : Input)
    {
        if (Order.find(Character) == std::string_view::npos)
        {
            throw std::runtime_error(
                "Invalid character in program: " + std::string(1, Character));
        }
    }

    // Sort characters according to their positions in the custom order
    std::sort(
        Input.begin(),
        Input.end(),
        [&Order](char a, char b)
        {
            return Order.find(a) < Order.find(b);
        });
}

// PART 1
// Calculates the distance using the original program
void SolvePart1(const std::string &FileName)
{
    std::println("\nPART 1");
    std::println("answer: {}", CalculateDistance(ReadInput(FileName)));
}

// PART 2
// Rearranges the program before calculating the total distance
void SolvePart2(const std::string &FileName)
{
    std::println("\nPART 2");
    std::string Input = ReadInput(FileName);
    RearrangeProgram(Input);
    std::println("answer: {}", CalculateDistance(Input));
}

int main()
{
    const std::string FileName{"input-2.txt"};

    std::println("ADVENT OF CODE 2026 - DAY 2");

    SolvePart1(FileName);
    SolvePart2(FileName);

    return 0;
}