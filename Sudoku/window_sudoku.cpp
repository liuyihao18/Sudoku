#include "stdafx.h"

#include "window_sudoku.h"

#include "io.h"
#include "registry.h"

namespace
{
	constexpr auto NAME = "窗口数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Window,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<WindowSudoku>();
			}
		},
		"window/"s
	);
}

std::string_view WindowSudoku::GetName() const
{
	return NAME;
}

void WindowSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 窗口数独额外约束输入格式：
	 *   - 每一行为一个窗口：x1 y1 x2 y2
	 */
	Windows.clear();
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
			Windows.emplace_back(positions[0], positions[1]);
		}
	}
}

void WindowSudoku::CheckExtraConstraints() const
{
	auto CheckWindow = [](const Position& p1, const Position& p2)
	{
		if (p1.first >= p2.first || p1.second >= p2.second
			|| (p2.first - p1.first) * (p2.second - p1.second) > 9)
		{
			std::ostringstream os;
			os << "- "sv << NAME << "约束错误："sv
				<< p1 << " -> "sv << p2 << "错误窗口\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
	};
	for (auto&& [p1, p2] : Windows)
	{
		CheckWindow(p1, p2);
	}
}

void WindowSudoku::InitExtraConstraints()
{
	for (auto&& [p1, p2] : Windows)
	{
		auto&& [i1, j1] = p1;
		auto&& [i2, j2] = p2;

		for (size_t i = i1; i <= i2; i++)
		{
			for (size_t j = j1; j <= j2; j++)
			{
				AddExtraConstraint(i, j, [i1, j1, i2, j2](const Sudoku& sudoku, const NumType num)
				{
					for (size_t ii = i1; ii <= i2; ii++)
					{
						for (size_t jj = j1; jj <= j2; jj++)
						{
							if (num == sudoku(ii, jj))
							{
								return false;
							}
						}
					}
					return true;
				});
			}
		}
	}
}
