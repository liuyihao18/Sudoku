#include "stdafx.h"

#include "thermometer_sudoku.h"

#include "io.h"
#include "registry.h"
#include "utils.h"

namespace
{
	constexpr auto NAME = "温度计数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Thermometer,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<ThermometerSudoku>();
			}
		},
		"thermometer/"s
	);
}

std::string_view ThermometerSudoku::GetName() const
{
	return NAME;
}

void ThermometerSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 温度计数独额外约束输入格式：
	 *   - 每一行一条温度计链，位置按从小到大排列
	 *   - x1 y1 x2 y2 x3 y3 ...
	 *   - 满足 Board(x1, y1) < Board(x2, y2) < Board(x3, y3) < ...
	 */
	Thermometers.clear();
	std::string line;
	while (std::getline(in, line))
	{
		if (Thermometer thermometer;
			IO::ParseLine(line, thermometer, NAME))
		{
			Thermometers.emplace_back(std::move(thermometer));
		}
	}
}

void ThermometerSudoku::CheckExtraConstraints() const
{
	for (const Thermometer& thermometer : Thermometers)
	{
		Utils::CheckContinuous(thermometer, 2, NAME);
	}
}

void ThermometerSudoku::InitExtraConstraints()
{
	for (const Thermometer& thermometer : Thermometers)
	{
		const size_t n = thermometer.size();
		for (size_t m = 0; m + 1 < n; ++m)
		{
			auto&& [i1, j1] = thermometer[m];
			auto&& [i2, j2] = thermometer[m + 1];
			AddExtraConstraint(i1, j1, [i2, j2](const Sudoku& sudoku, const NumType num)
			{
				return !sudoku(i2, j2) || num < sudoku(i2, j2);
			});
			AddExtraConstraint(i2, j2, [i1, j1](const Sudoku& sudoku, const NumType num)
			{
				return !sudoku(i1, j1) || sudoku(i1, j1) < num;
			});
		}
	}
}
