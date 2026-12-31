#include "stdafx.h"

#include "small_killer_sudoku.h"

#include "io.h"
#include "registry.h"

namespace 
{
	constexpr auto NAME = "小杀手数独"sv;

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::SmallKiller,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<SmallKillerSudoku>();
			}
		},
		"small_killer/"s
	);

	std::vector<Position> GetMainDiagonal(int32_t offset)
	{
		std::vector<Position> diagonalPositions;
		for (size_t i = 0; i < ROW_SIZE; i++)
		{
			Position p = { i, i + offset };
			if (IsValidPosition(p))
			{
				diagonalPositions.emplace_back(p);
			}
		}
		return diagonalPositions;
	}

	std::vector<Position> GetAntiDiagonal(int32_t offset)
	{
		std::vector<Position> antiDiagonalPositions;
		for (size_t i = 0; i < ROW_SIZE; i++)
		{
			Position p = { i, COL_SIZE - i - offset - 1 };
			if (IsValidPosition(p))
			{
				antiDiagonalPositions.emplace_back(p);
			}
		}
		return antiDiagonalPositions;
	}
}

std::string_view SmallKillerSudoku::GetName() const
{
	return NAME;
}

void SmallKillerSudoku::ReadExtraConstraints(std::istream& in)
{
	/**
	 * 小杀手数独额外约束输入格式：
	 *   - 每一行九个斜线和
	 *   - sum1 sum2 sum3 ...
	 *   - 按顺时针顺序绕一圈
	 */	
	size_t i = 0;
	std::array<std::vector<NumType>*, 4> SmallKillers =
	{
		&NorthwestSmallKiller,
		&NortheastSmallKiller,
		&SoutheastSmallKiller,
		&SouthwestSmallKiller
	};
	std::string line;
	while (std::getline(in, line) && i < SmallKillers.size())
	{
		SmallKillers[i]->clear();
		if (IO::ParseLine(line, *SmallKillers[i], NAME))
		{
			i++;
		}
	}
}

void SmallKillerSudoku::CheckExtraConstraints() const
{
	auto CheckSmallKiller = [](const std::vector<NumType>& SmallKiller)
	{
		if (SmallKiller.size() != 9 || SmallKiller.empty()
			|| SmallKiller.front() != 0 || SmallKiller.back() != 0)
		{
			std::ostringstream os;
			os << "- "sv << NAME << "约束错误\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
	};
	CheckSmallKiller(NorthwestSmallKiller);
	CheckSmallKiller(NortheastSmallKiller);
	CheckSmallKiller(SoutheastSmallKiller);
	CheckSmallKiller(SouthwestSmallKiller);
}

void SmallKillerSudoku::InitExtraConstraints()
{
	Killers.clear();

	auto transformKiller = [this](const std::vector<NumType>& SmallKiller, bool main, bool revert)
	{
		for (size_t i = 0, n = SmallKiller.size(); i < n; i++)
		{
			const NumType Sum = SmallKiller[i];
			if (Sum <= 0)
			{
				continue;
			}
			int32_t offset = revert ? -static_cast<int32_t>(i) : static_cast<int32_t>(i);
			Killer killer =
			{
				.Sum = Sum,
				.Positions = main ? GetMainDiagonal(offset) : GetAntiDiagonal(offset)
			};
			Killers.emplace_back(std::move(killer));
		}
	};

	transformKiller(NorthwestSmallKiller, true, false);
	transformKiller(NortheastSmallKiller, false, true);
	transformKiller(SoutheastSmallKiller, true, true);
	transformKiller(SouthwestSmallKiller, false, false);

	KillerSudoku::InitExtraConstraints();
}
