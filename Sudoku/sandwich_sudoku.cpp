#include "stdafx.h"

#include "sandwich_sudoku.h"

#include "io.h"
#include "registry.h"
#include "utils.h"

namespace
{
	constexpr auto NAME = "三明治数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Sandwich,
		{
			.Name = NAME,
			.Constructor = 
			[] {
				return std::make_shared<SandwichSudoku>();
			},
		} // ,
		  // "sandwich/"s
	);
}

std::string_view SandwichSudoku::GetName() const
{
	return NAME;
}

void SandwichSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 三明治数独额外约束输入格式：
	 *   - 第一行为每一列的三明治
	 *   - 第二行为每一行的三明治
	 */
	size_t i = 0;
	std::array<std::vector<NumType>*, 2> Sandwiches =
	{
		&ColSandwiches,
		&RowSandwiches
	};
	std::string line;
	while (std::getline(in, line) && i < Sandwiches.size())
	{
		if (IO::ParseLine(line, *Sandwiches[i], NAME))
		{
			++i;
		}
	}
}

void SandwichSudoku::CheckExtraConstraints() const
{
	auto CheckSandwiches = [](const std::vector<NumType>& Sandwitches)
	{
		if (Sandwitches.size() != 9)
		{
			std::ostringstream os;
			os << "- "sv << NAME << "约束错误\n"sv;
			throw std::runtime_error(os.str());
		}
	};
	CheckSandwiches(RowSandwiches);
	CheckSandwiches(ColSandwiches);
}

void SandwichSudoku::InitExtraConstraints()
{
	for (size_t i = 0; i < ROW_SIZE; ++i)
	{
		for (size_t j = 0; j < COL_SIZE; ++j)
		{
			AddExtraConstraint(i, j,
				[row = i, col = j,
				rowSandwich = RowSandwiches[i], colSandwich = ColSandwiches[j]]
				(const Sudoku& sudoku, const NumType num)
				{
					size_t row1col = INDEX_NONE;
					size_t row9col = INDEX_NONE;
					size_t col1row = INDEX_NONE;
					size_t col9row = INDEX_NONE;
					if (num == 1)
					{
						row1col = col;
						col1row = row;
					}
					if (num == 9)
					{
						row9col = col;
						col9row = row;
					}
					auto FindRowNumCol = [&sudoku](size_t row, NumType num)
						{
							for (size_t j = 0; j < COL_SIZE; ++j)
							{
								if (sudoku(row, j) == num)
								{
									return j;
								}
							}
							return INDEX_NONE;
						};
					if (row1col == INDEX_NONE)
					{
						row1col = FindRowNumCol(row, 1);
					}
					if (row9col == INDEX_NONE)
					{
						row9col = FindRowNumCol(row, 9);
					}
					auto FindColNumRow = [&sudoku](size_t col, NumType num)
						{
							for (size_t i = 0; i < ROW_SIZE; ++i)
							{
								if (sudoku(i, col) == num)
								{
									return i;
								}
							}
							return INDEX_NONE;
						};
					if (col1row == INDEX_NONE)
					{
						col1row = FindColNumRow(col, 1);
					}
					if (col9row == INDEX_NONE)
					{
						col9row = FindColNumRow(col, 9);
					}
					bool satisfied = true;
					if (row1col != INDEX_NONE && row9col != INDEX_NONE)
					{
						std::vector<Position> positions;
						for (size_t j = std::min(row1col, row9col) + 1;
							j < std::max(row1col, row9col); ++j)
						{
							positions.emplace_back(row, j);
						}
						satisfied &= Utils::SatisfySumConstraints(sudoku, positions, rowSandwich, row, col, num);
					}
					if (col1row != INDEX_NONE && col9row != INDEX_NONE)
					{
						std::vector<Position> positions;
						for (size_t i = std::min(col1row, col9row) + 1;
							i < std::max(col1row, col9row); ++i)
						{
							positions.emplace_back(i, col);
						}
						satisfied &= Utils::SatisfySumConstraints(sudoku, positions, colSandwich, row, col, num);
					}
					return satisfied;
				});
		}
	}
}
