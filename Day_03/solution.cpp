#include <print>
#include <vector>
#include <string>
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <utility>
#include <cstdint>

struct TreeData
{
    char TreeSymbol{'#'};
    std::vector<std::string> Grid{};
    std::vector<std::vector<std::size_t>> TreeRows{};

    bool bIsValid(std::size_t Row, std::size_t Column) const
    {
        return Row < Grid.size() && Column < Grid[Row].size();
    }

    bool bIsTree(std::size_t Row, std::size_t Column) const
    {
        if (!bIsValid(Row, Column))
        {
            throw std::out_of_range("TreeData::bIsTree: Row or Column is out of bounds");
        }

        return Grid[Row][Column] == TreeSymbol;
    }
};

TreeData ReadInput(const std::string &FileName)
{
    std::ifstream File(FileName);

    if (!File.is_open())
    {
        throw std::runtime_error("Could not open file: " + FileName);
    }

    TreeData Result;

    std::string Line;
    std::size_t Row{};
    while (std::getline(File, Line))
    {
        Result.Grid.push_back(Line);
        Result.TreeRows.emplace_back();

        for (std::size_t Col = 0; Col < Line.size(); ++Col)
        {
            if (Result.bIsTree(Row, Col))
            {
                Result.TreeRows[Row].push_back(Col);
            }
        }

        ++Row;
    }

    if (Result.Grid.empty())
    {
        throw std::runtime_error("Input file is empty");
    }

    return Result;
}

std::size_t CountGridSquares(const TreeData &Data)
{
    std::size_t SquareCount{};
    for (std::size_t Row = 0; Row < Data.TreeRows.size(); ++Row)
    {
        const auto &Columns = Data.TreeRows[Row];

        for (std::size_t i = 0; i < Columns.size(); ++i)
        {
            for (std::size_t j = i + 1; j < Columns.size(); ++j)
            {
                const std::size_t SideLength = Columns[j] - Columns[i];

                if (!Data.bIsValid(Row + SideLength, Columns[j]))
                {
                    continue;
                }

                if (Data.bIsTree(Row + SideLength, Columns[i]) && Data.bIsTree(Row + SideLength, Columns[j]))
                {
                    ++SquareCount;
                }
            }
        }
    }

    return SquareCount;
}

std::size_t CountSquares(const TreeData& Data)
{
    std::size_t SquareCount{};

    auto IsBefore = [](std::int32_t AR, std::int32_t AC,
                       std::int32_t BR, std::int32_t BC)
    {
        return AR < BR || (AR == BR && AC < BC);
    };

    auto IsInBounds = [&Data](std::int32_t Row, std::int32_t Column)
    {
        return Row >= 0 && Column >= 0 &&
               Row < static_cast<std::int32_t>(Data.Grid.size()) &&
               Column < static_cast<std::int32_t>(
                   Data.Grid[static_cast<std::size_t>(Row)].size());
    };

    for (std::size_t IRow = 0; IRow < Data.TreeRows.size(); ++IRow)
    {
        const auto& IColumns = Data.TreeRows[IRow];

        for (std::size_t IColumn = 0; IColumn < IColumns.size(); ++IColumn)
        {
            for (std::size_t JRow = 0; JRow < Data.TreeRows.size(); ++JRow)
            {
                const auto& JColumns = Data.TreeRows[JRow];

                for (std::size_t JColumn = 0; JColumn < JColumns.size(); ++JColumn)
                {
                    if (JRow < IRow || (JRow == IRow && JColumn <= IColumn))
                    {
                        continue;
                    }

                    const std::int32_t DeltaRow = static_cast<std::int32_t>(JRow) - static_cast<std::int32_t>(IRow);

                    const std::int32_t DeltaColumn = static_cast<std::int32_t>(JColumns[JColumn]) - static_cast<std::int32_t>(IColumns[IColumn]);

                    for (int Rotation = 0; Rotation < 2; ++Rotation)
                    {
                        const std::int32_t PerpendicularRow =
                            Rotation == 0 ? -DeltaColumn : DeltaColumn;

                        const std::int32_t PerpendicularColumn =
                            Rotation == 0 ? DeltaRow : -DeltaRow;

                        const std::int32_t CRow = static_cast<std::int32_t>(IRow) + PerpendicularRow;
                        const std::int32_t CColumn = static_cast<std::int32_t>(IColumns[IColumn]) + PerpendicularColumn;
                        const std::int32_t DRow = static_cast<std::int32_t>(JRow) + PerpendicularRow;
                        const std::int32_t DColumn = static_cast<std::int32_t>(JColumns[JColumn]) + PerpendicularColumn;

                        if (!IsBefore(IRow, IColumns[IColumn], CRow, CColumn) ||
                            !IsBefore(IRow, IColumns[IColumn], DRow, DColumn) ||
                            !IsBefore(JRow, JColumns[JColumn], CRow, CColumn))
                        {
                            continue;
                        }

                        if (!IsInBounds(CRow, CColumn) ||
                            !IsInBounds(DRow, DColumn))
                        {
                            continue;
                        }

                        if (Data.bIsTree(CRow, CColumn) &&
                            Data.bIsTree(DRow, DColumn))
                        {
                            ++SquareCount;
                        }
                    }
                }
            }
        }
    }

    return SquareCount;
}

void SolvePart1(const TreeData &InputData)
{
    std::println("\nPART 1");

    std::println("answer: {}", CountGridSquares(InputData));
}

void SolvePart2(const TreeData &InputData)
{
    std::println("\nPART 2");

    std::println("answer: {}", CountSquares(InputData));
}

int main()
{
    const std::string InputFileName{"input-3.txt"};
    TreeData InputData = ReadInput(InputFileName);

    std::println("ADVENT OF CODE 2026 - DAY 2");

    SolvePart1(InputData);

    SolvePart2(InputData);

    return 0;
}