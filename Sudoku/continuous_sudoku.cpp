#include "stdafx.h"

#include "continuous_sudoku.h"

#include "io.h"
#include "registry.h"
#include "utils.h"

namespace
{
	constexpr auto NAME = "连续数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Continuous,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<ContinuousSudoku>();
			}
		},
		"continuous/"s
	);
}

std::string_view ContinuousSudoku::GetName() const
{
	return NAME;
}

void ContinuousSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 连续数独额外约束输入格式：
	 *   - 每一行一条连续约束
	 *   - x1 y1 x2 y2
	 *   - 满足 |Board(x1, y1) - Board(x2, y2)| = 1
	 */
	ContinuousPositions.clear();
	std::string line;
	while (std::getline(in, line))
	{
		if (std::vector<Position> positions;
			IO::ParseLine(line, positions, NAME))
		{
			if (positions.size() != 2)
			{
				std::ostringstream os;
				os << "- "sv << NAME << "约束错误："sv << line << " 点数错误\n"sv;
				std::cerr << os.str();
				throw std::runtime_error(os.str());
			}
			ContinuousPositions.emplace_back(positions[0], positions[1]);
		}
	}
}

void ContinuousSudoku::CheckExtraConstraints() const
{
	for (auto&& [p1, p2] : ContinuousPositions)
	{
		Utils::CheckContinuous(p1, p2, 1, NAME);
	}
}

void ContinuousSudoku::InitExtraConstraints()
{
	for (auto&& [p1, p2] : ContinuousPositions)
	{
		auto&& [i1, j1] = p1;
		auto&& [i2, j2] = p2;
		AddExtraConstraint(i1, j1, [i2, j2](const Sudoku& sudoku, const NumType num)
		{
			return !sudoku(i2, j2) || sudoku(i2, j2) - num == 1 || num - sudoku(i2, j2) == 1;
		});
		AddExtraConstraint(i2, j2, [i1, j1](const Sudoku& sudoku, const NumType num)
		{
			return !sudoku(i1, j1) || sudoku(i1, j1) - num == 1 || num - sudoku(i1, j1) == 1;
		});
	}
}
