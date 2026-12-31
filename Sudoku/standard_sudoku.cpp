#include "stdafx.h"

#include "standard_sudoku.h"

#include "registry.h"

namespace
{
	constexpr auto NAME{ "标准数独"sv };

	const bool registered = Registry::GetInstance().RegisterSudoku(
		SudokuType::Standard,
		{
			.Name = NAME,
			.Constructor =
			[] {
				return std::make_shared<StandardSudoku>();
			},
			.TestDataPath = "standard/"s
		}
	);
}

std::string_view StandardSudoku::GetName() const
{
	return NAME;
}
