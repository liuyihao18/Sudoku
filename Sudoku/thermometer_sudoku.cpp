#include "stdafx.h"

#include "thermometer_sudoku.h"

#include "io.h"
#include "registry.h"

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
			},
			.TestDataPath = "thermometer/"s
		}
	);

	void Check(const size_t i1, const size_t j1, const size_t i2, const size_t j2)
	{
		if (const int si1 = static_cast<int>(i1), sj1 = static_cast<int>(j1),
		              si2 = static_cast<int>(i2), sj2 = static_cast<int>(j2);
			abs(si2 - si1) > 1 || abs(sj2 - sj1) > 1)
		{
			std::ostringstream os;
			os << "- "sv << "约束错误：("sv
				<< si1 + 1 << ", "sv << sj1 + 1 << ") < ("sv << si2 + 1 << ", "sv << sj2 + 1 << ") 不连续\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
	}
}

std::string_view ThermometerSudoku::GetName() const
{
	return NAME;
}

void ThermometerSudoku::InitializeConstraints()
{
	for (const Thermometer& thermometer : Thermometers)
	{
		const size_t n = thermometer.size();
		for (size_t m = 0; m + 1 < n; m++)
		{
			auto&& [i1, j1] = thermometer[m];
			auto&& [i2, j2] = thermometer[m + 1];
			Check(i1, j1, i2, j2);

			AddConstraint(i1, j1, [i2, j2](const Sudoku& sudoku, const NumType num)
			{
				return !sudoku(i2, j2) || num < sudoku(i2, j2);
			});
			AddConstraint(i2, j2, [i1, j1](const Sudoku& sudoku, const NumType num)
			{
				return !sudoku(i1, j1) || sudoku(i1, j1) < num;
			});
		}
	}
}

void ThermometerSudoku::Read(std::istream& in)
{
	Super::Read(in);

	/**
	 * 温度计数独额外约束输入格式：
	 *   - 每一行一条温度计链，位置按从小到大排列
	 *   - x1 y1 x2 y2 x3 y3 ...
	 *   - 满足 Board(x1, y1) < Board(x2, y2) < Board(x3, y3) < ...
	 */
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
