#include "stdafx.h"

#include "registry.h"

Registry &Registry::GetInstance()
{
	static Registry registry;
	return registry;
}

bool Registry::RegisterSudoku(SudokuType type, SudokuMetaData &&metaData)
{
	if (Registrants.contains(type))
	{
		std::ostringstream os;
		os << "- "sv << metaData.Name << "重复注册"sv << "\n"sv;
		std::cerr << os.str();
	}
	Registrants[type] = std::move(metaData);
	return true;
}

std::shared_ptr<class Sudoku> Registry::CreateSudoku(SudokuType type)
{
	if (!Registrants.contains(type))
	{
		std::ostringstream os;
		os << "- "sv << static_cast<int>(type) << "未注册"sv << "\n"sv;
		std::cerr << os.str();
		throw std::runtime_error(os.str());
	}
	return Registrants[type].Constructor();
}
