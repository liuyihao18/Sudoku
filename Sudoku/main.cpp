#include "stdafx.h"

#include "registry.h"
#include "solver.h"
#include "sudoku.h"
#include "test.h"

namespace
{
	std::string GetCurrentTimestamp()
	{
		const std::chrono::system_clock::time_point timePoint = std::chrono::system_clock::now();
		const std::time_t timestamp = std::chrono::system_clock::to_time_t(timePoint);
		return std::to_string(timestamp);
	}

	const std::filesystem::path LOG_PATH = "log/"s + GetCurrentTimestamp() + ".log"s;

	std::shared_ptr<Sudoku> ReadSudoku(std::istream& in)
	{
		int32_t type = 0;
		in >> type;

		std::shared_ptr<Sudoku> sudoku = Registry::GetInstance().CreateSudoku(static_cast<SudokuType>(type));

		in >> *sudoku;
		return sudoku;
	}
}

void SolveSudoku(const std::filesystem::path& path)
{
	std::ostringstream os;
	os << "文件: "sv << path << '\n';
#ifdef _DEBUG
	os << "模式: Debug"sv << '\n';
#elif NDEBUG
	os << "模式: Release"sv << '\n';
#endif
	if (!std::filesystem::exists(path))
	{
		os << "- 找不到文件: "sv << path << "\n\n"sv;
		std::cout << os.str();
		return;
	}
	std::ifstream is(path);
	try 
	{
		auto start = std::chrono::system_clock::now();
		auto sudoku = ReadSudoku(is);
		Solver::Solve(*sudoku);
		auto end = std::chrono::system_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		os << "用时: "sv << duration << "\n\n"sv;
		os << *sudoku << '\n';
		std::cout << os.str();
		std::ofstream log(LOG_PATH, std::ios::app);
		log << os.str();
	}
	catch (const std::runtime_error& re)
	{
		os << re.what() << '\n';
		std::cout << os.str();
		throw re;
	}
}

int main(const int argc, char **argv)
{
	try 
	{
		if (argc > 1)
		{
			SolveSudoku(argv[1]);
		}
		else
		{
			TestAll();
		}
	}
	catch (const std::runtime_error&)
	{
		return -1;
	}
	return 0;
}
