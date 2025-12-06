#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>

class BitcoinExchange {
	private:
		std::map<std::string, float> data;

	public:
		BitcoinExchange(std::ifstream &file1, const std::string &file);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	storeData(std::ifstream &file);
		void 	printData() const;
		void	processInput(const std::string &file);
};

#endif
