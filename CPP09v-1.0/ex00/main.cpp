#include "BitcoinExchange.hpp"

int main(int argc, char **argv) {
	if (argc != 2) {
		std::cerr << "Error: could not open file." << std::endl;
		return 1;
	}

	std::ifstream data("data.csv");
	if (!data.is_open()) {
		std::cerr << "Error: could not open data.csv." << std::endl;
		return 1;
	}

	std::string inputFile = argv[1];
	BitcoinExchange btc(data, inputFile);
	data.close();
	return 0;
}
