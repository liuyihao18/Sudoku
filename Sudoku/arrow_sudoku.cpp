#include "stdafx.h"

#include "arrow_sudoku.h"

#include "io.h"
#include "registry.h"
#include "utils.h"

namespace
{
	constexpr auto NAME = "箭头数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Arrow,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<ArrowSudoku>();
			}
		},
		"arrow/"s
	);
}

std::string_view ArrowSudoku::GetName() const
{
	return NAME;
}

void ArrowSudoku::AddExtraConstraints()
{
	for (const Arrow& arrow : Arrows)
	{
		for (auto&& [i, j] : arrow)
		{
			AddExtraConstraint(i, j, [arrow, i, j](const Sudoku& sudoku, const NumType num)
			{
				bool isStart = false;
				NumType sum = 0;
				if (auto&& [startI, startJ] = arrow[0];
					i == startI && j == startJ)
				{
					isStart = true;
					sum = num;
				}
				else
				{
					isStart = false;
					sum = sudoku(startI, startJ);
				}

				bool hasZero = false;
				NumType temp = 0;
				for (size_t index = 1, n = arrow.size(); index < n; index++)
				{
					auto&& [ii, jj] = arrow[index];
					if (ii == i && jj == j)
					{
						continue;
					}
					hasZero |= sudoku(ii, jj) == 0;
					temp += sudoku(ii, jj);
				}

				return isStart
					       ? (hasZero ? temp < sum : temp == sum)
					       : sum == 0 || (hasZero ? temp + num < sum : temp + num == sum);
			});
		}
	}
}

void ArrowSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 箭头数独额外约束输入格式：
	 *   - 每一行一个箭头，第一个元素是箭头起点
	 *   - x1 y1 x2 y2 x3 y3 ...
	 *   - 满足 Board(x1, y1) = Board(x2, y2) + Board(x3, y3) + ...
	 */
	Arrows.clear();
	std::string line;
	while (std::getline(in, line))
	{
		if (Arrow arrow;
			IO::ParseLine(line, arrow, NAME))
		{
			Arrows.emplace_back(std::move(arrow));
		}
	}
}

void ArrowSudoku::CheckExtraConstraints() const
{
	for (const Arrow& arrow : Arrows)
	{
		Utils::CheckContinuous(arrow, 2, NAME);
	}
}
