#include "stdafx.h"

#include "registry.h"

Registry &Registry::GetInstance()
{
	static Registry registry;
	return registry;
}

bool Registry::RegisterSudoku(SudokuType type, SudokuMetaData&& metaData, std::string&& testDataPath)
{
	AllRegistrants[type] = std::move(metaData);
	if (!testDataPath.empty())
	{
		AllTestDataPath[type] = std::move(testDataPath);
	}
	return true;
}

std::shared_ptr<class Sudoku> Registry::CreateSudoku(SudokuType type)
{
	if (!AllRegistrants.contains(type))
	{
		std::ostringstream os;
		os << "- "sv << static_cast<int>(type) << "未注册"sv << "\n"sv;
		std::cerr << os.str();
		throw std::runtime_error(os.str());
	}
	return AllRegistrants[type].Constructor();
}

std::vector<std::string> Registry::GetAllTestDataPath() const
{
	std::vector<std::string> allPath;
	for (const auto& [_, path] : AllTestDataPath)
	{
		allPath.emplace_back(path);
	}
	return allPath;
}
