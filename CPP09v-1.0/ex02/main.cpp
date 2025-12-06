#include "PmergeMe.hpp"
#include <cstdlib>   // for std::strtol
#include <climits>   // for INT_MAX

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}

	std::vector<unsigned int> input;

	for (int i = 1; i < argc; ++i)
	{
		char *end;
		long val = std::strtol(argv[i], &end, 10);

		// Validate input: must be a non-negative integer within range
		if (*end != '\0' || val < 0 || val > INT_MAX)
		{
			std::cerr << "Error" << std::endl;
			return 1;
		}
		input.push_back(static_cast<unsigned int>(val));
	}

	try
	{
		PmergeMe sorter;
		sorter.setInput(input);

		std::cout << "Before: ";
		for (size_t i = 0; i < input.size(); ++i)
			std::cout << input[i] << " ";
		std::cout << std::endl;
		std::vector<unsigned int> sorted = sorter.mergeInsertVector(input);

		std::cout << "After:  ";
		for (size_t i = 0; i < sorted.size(); ++i)
			std::cout << sorted[i] << " ";
		std::cout << std::endl;

		std::cout << "Comparisons: " << sorter.getCounter() << std::endl;
	}
	catch (...)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	return 0;
}
