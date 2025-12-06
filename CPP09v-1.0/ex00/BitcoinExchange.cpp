#include "BitcoinExchange.hpp"

namespace {

std::string trim(const std::string &str) {
	std::string::size_type start = 0;
	while (start < str.size() && (str[start] == ' ' || str[start] == '\t' || str[start] == '\r'))
		++start;
	std::string::size_type end = str.size();
	while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\t' || str[end - 1] == '\r'))
		--end;
	return str.substr(start, end - start);
}

bool isLeapYear(int year) {
	return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

bool isValidDate(const std::string &date) {
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	std::string yearStr = date.substr(0, 4);
	std::string monthStr = date.substr(5, 2);
	std::string dayStr = date.substr(8, 2);
	for (size_t i = 0; i < yearStr.size(); ++i)
		if (!std::isdigit(yearStr[i]))
			return false;
	for (size_t i = 0; i < monthStr.size(); ++i)
		if (!std::isdigit(monthStr[i]))
			return false;
	for (size_t i = 0; i < dayStr.size(); ++i)
		if (!std::isdigit(dayStr[i]))
			return false;
	int year = std::atoi(yearStr.c_str());
	int month = std::atoi(monthStr.c_str());
	int day = std::atoi(dayStr.c_str());
	if (month < 1 || month > 12)
		return false;
	static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int maxDay = daysInMonth[month - 1];
	if (month == 2 && isLeapYear(year))
		maxDay = 29;
	return (day >= 1 && day <= maxDay);
}

bool parseFloatStrict(const std::string &input, float &value) {
	if (input.empty())
		return false;
	char *end = 0;
	const char *cstr = input.c_str();
	value = strtof(cstr, &end);
	if (end == cstr || *end != '\0')
		return false;
	return true;
}

} // namespace

static int parseInputCSV(std::ifstream &file) {
	std::string line;
	if (!std::getline(file, line))
		return 1;
	if (line != "date,exchange_rate" && line != "date,exchange_rate\r")
    	return 1;
	while (std::getline(file, line)) {
		std::string trimmedLine = trim(line);
		if (trimmedLine.empty())
			continue;
		std::stringstream ss(trimmedLine);
		std::string date, rateStr;
		if (!std::getline(ss, date, ',') || !std::getline(ss, rateStr))
			return 1;
		date = trim(date);
		rateStr = trim(rateStr);
		if (!isValidDate(date))
			return 1;
		float rate = 0.0f;
		if (!parseFloatStrict(rateStr, rate) || rate < 0.0f)
			return 1;
	}
	return 0;
}

BitcoinExchange::BitcoinExchange(std::ifstream &file1, const std::string &file) {
	storeData(file1);
	processInput(file);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) { *this = other; }

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
	if (this != &other)
		this->data = other.data;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::storeData(std::ifstream &file) {
	if (parseInputCSV(file)) {
		std::cerr << "Error: invalid data.csv format." << std::endl;
		return;
	}
	file.clear();
	file.seekg(0);
	std::string line;
	std::getline(file, line);
	while (std::getline(file, line)) {
		std::string trimmedLine = trim(line);
		if (trimmedLine.empty())
			continue;
		std::stringstream ss(trimmedLine);
		std::string date, rateStr;
		if (std::getline(ss, date, ',') && std::getline(ss, rateStr)) {
			date = trim(date);
			rateStr = trim(rateStr);
			float rate = 0.0f;
			if (parseFloatStrict(rateStr, rate))
				this->data[date] = rate;
		}
	}
}

void BitcoinExchange::processInput(const std::string &filename) {
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		std::cerr << "Error: could not open input file." << std::endl;
		return;
	}

	std::string line;
	if (!std::getline(file, line))
		return;
	if (line != "date | value" && line != "date | value\r") {
		std::cerr << "Error: bad header => " << line << std::endl;
		return;
	}

	while (std::getline(file, line)) {
		if (line.empty())
			continue;

		std::stringstream ss(line);
		std::string date, valueStr;

		//checking syle of input
		if (!std::getline(ss, date, '|') || !std::getline(ss, valueStr)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		date = trim(date);
		valueStr = trim(valueStr);

		if (!isValidDate(date)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		//value betsir float w end kermel ekher sater lezim ykun /0
		float value = 0.0f;
		if (!parseFloatStrict(valueStr, value)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0) {
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000) {
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}

		//finds first date not less than date
		//y3nde if not exact match, move one step back to get the closest earlier date
		std::map<std::string, float>::const_iterator it = this->data.lower_bound(date);
		if (it == this->data.end() || it->first != date) {
			if (it == this->data.begin()) {
				std::cerr << "Error: no earlier date in database." << std::endl;
				continue;
			}
			--it;
		}
		std::cout << date << " => " << value << " = " << value * it->second << std::endl;
	}
	file.close();
}

void BitcoinExchange::printData() const {
	for (std::map<std::string, float>::const_iterator it = data.begin(); it != data.end(); ++it)
		std::cout << it->first << " => " << it->second << std::endl;
}
