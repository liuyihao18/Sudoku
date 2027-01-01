#include "stdafx.h"

#include "registry.h"

void SolveSudoku(const std::filesystem::path& path);

namespace
{
	constexpr bool TEST_ALL = true;
	constexpr SudokuType TEST_SINGLE_TYPE = SudokuType::Sandwich;

	const std::string TEST_DATA_PATH = "test_data/"s;

	void TestSudoku(const std::string& dirName)
	{
		for (size_t i = 1; i <= 5; ++i)
		{
			const auto filename = "sudoku"s + std::to_string(i) + ".txt"s;
			std::filesystem::path path(TEST_DATA_PATH + dirName + filename);
			SolveSudoku(path);
		}
	}
}

void TestAll()
{
	const auto start = std::chrono::system_clock::now();
	std::cout << "*** 开始批量测试 ***\n\n"sv;

	if constexpr (TEST_ALL)
	{
		for (const auto& path : Registry::GetInstance().GetAllTestDataPath())
		{
			TestSudoku(path);
		}
	}
	else
	{
		TestSudoku(Registry::GetInstance().GetTypeTestDataPath(TEST_SINGLE_TYPE));
	}

	const auto end = std::chrono::system_clock::now();
	const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
	std::cout << "*** 总用时："sv << duration << " ***\n"sv;
}
