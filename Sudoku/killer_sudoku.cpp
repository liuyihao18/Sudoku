#include "stdafx.h"

#include "killer_sudoku.h"

#include "io.h"
#include "registry.h"
#include "utils.h"

namespace
{
	constexpr auto NAME = "杀手数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Killer,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<KillerSudoku>();
			}
		},
		"killer/"s
	);
}

std::string_view KillerSudoku::GetName() const
{
	return NAME;
}

void KillerSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 杀手数独额外约束输入格式：
	 *   - 每一行一个范围和
	 *   - sum x1 y1 x2 y2 ...
	 *   - 满足 sum = Board(x1, y1) + Board(x2, y2) + ...
	 */
	Killers.clear();
	std::string line;
	while (std::getline(in, line))
	{
		if (Killer killer;
			IO::ParseLine(line, killer.Sum, killer.Positions, NAME))
		{
			Killers.emplace_back(std::move(killer));
		}
	}
}

void KillerSudoku::CheckExtraConstraints() const
{
	for (const Killer& killer : Killers)
	{
		Utils::CheckAreaContinuous(killer.Positions);
	}
}

void KillerSudoku::InitExtraConstraints()
{
	for (const Killer& killer : Killers)
	{
		for (auto&& [i, j] : killer.Positions)
		{
			AddExtraConstraint(i, j, [killer, i, j](const Sudoku& sudoku, const NumType num)
			{
				bool hasZero = false;
				NumType temp = 0;
				for (auto&& [ii, jj] : killer.Positions)
				{
					if (ii == i && jj == j)
					{
						continue;
					}
					hasZero |= sudoku(ii, jj) == 0;
					temp += sudoku(ii, jj);
				}
				return hasZero ? temp + num < killer.Sum : temp + num == killer.Sum;
			});
		}
	}
}
