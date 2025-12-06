#include "BitcoinExchange.hpp"

/* ---------- helper functions in anonymous namespace ---------- */

namespace {

std::string trim(const std::string &str) {
    std::string::size_type start = 0;
    while (start < str.size() &&
          (str[start] == ' ' || str[start] == '\t' || str[start] == '\r'))
        ++start;

    std::string::size_type end = str.size();
    while (end > start &&
          (str[end - 1] == ' ' || str[end - 1] == '\t' || str[end - 1] == '\r'))
        --end;

    return str.substr(start, end - start);
}

bool isLeapYear(int year) {
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

bool isValidDate(const std::string &date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    std::string yearStr  = date.substr(0, 4);
    std::string monthStr = date.substr(5, 2);
    std::string dayStr   = date.substr(8, 2);

    for (size_t i = 0; i < yearStr.size(); ++i)
        if (!std::isdigit(yearStr[i]))
            return false;
    for (size_t i = 0; i < monthStr.size(); ++i)
        if (!std::isdigit(monthStr[i]))
            return false;
    for (size_t i = 0; i < dayStr.size(); ++i)
        if (!std::isdigit(dayStr[i]))
            return false;

    int year  = std::atoi(yearStr.c_str());
    int month = std::atoi(monthStr.c_str());
    int day   = std::atoi(dayStr.c_str());

    if (month < 1 || month > 12)
        return false;

    static const int daysInMonth[] =
        {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;

    return (day >= 1 && day <= maxDay);
}

// strict float parser: "123.45", not "12abc"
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

} // anonymous namespace

/* ---------- class methods ---------- */

BitcoinExchange::BitcoinExchange(const std::string &dataFilename,
                                 const std::string &inputFilename) {
    storeData(dataFilename);
    processInput(inputFilename);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) {
    *this = other;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
    if (this != &other)
        this->_data = other._data;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

/*
 * Reads data.csv, validates each line,
 * and fills _data[date] = rate.
 */
void BitcoinExchange::storeData(const std::string &dataFilename) {
    std::ifstream file(dataFilename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open data file." << std::endl;
        return;
    }

    std::string line;

    // Check header
    if (!std::getline(file, line)) {
        std::cerr << "Error: empty data file." << std::endl;
        return;
    }
    if (line != "date,exchange_rate" && line != "date,exchange_rate\r") {
        std::cerr << "Error: invalid data.csv header." << std::endl;
        return;
    }

    while (std::getline(file, line)) {
        std::string trimmedLine = trim(line);
        if (trimmedLine.empty())
            continue;

        std::stringstream ss(trimmedLine);
        std::string date, rateStr;

        if (!std::getline(ss, date, ',') || !std::getline(ss, rateStr)) {
            std::cerr << "Error: invalid data.csv line: " << trimmedLine << std::endl;
            continue;
        }

        date    = trim(date);
        rateStr = trim(rateStr);

        if (!isValidDate(date)) {
            std::cerr << "Error: invalid date in data.csv: " << date << std::endl;
            continue;
        }

        float rate = 0.0f;
        if (!parseFloatStrict(rateStr, rate) || rate < 0.0f) {
            std::cerr << "Error: invalid rate in data.csv: " << rateStr << std::endl;
            continue;
        }

        // Store (last one wins if duplicate dates)
        _data[date] = rate;
    }

    if (_data.empty())
        std::cerr << "Warning: no valid entries in data file." << std::endl;
}

/*
 * Reads input.txt, validates each line,
 * finds the correct rate (exact or closest lower date),
 * and prints: date => value = result
 */
void BitcoinExchange::processInput(const std::string &filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;

    // Check header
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

        // split "date | value"
        if (!std::getline(ss, date, '|') || !std::getline(ss, valueStr)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        date    = trim(date);
        valueStr = trim(valueStr);

        // date check
        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        // value check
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

        if (_data.empty()) {
            std::cerr << "Error: database is empty." << std::endl;
            continue;
        }

        // find first date not less than 'date'
        std::map<std::string, float>::const_iterator it = _data.lower_bound(date);

        // if no exact or later date, or it's later but not equal:
        if (it == _data.end() || it->first != date) {
            // go to previous (closest earlier)
            if (it == _data.begin()) {
                std::cerr << "Error: no earlier date in database." << std::endl;
                continue;
            }
            --it;
        }

        float result = value * it->second;
        std::cout << date << " => " << value << " = " << result << std::endl;
    }

    file.close();
}

void BitcoinExchange::printData() const {
    for (std::map<std::string, float>::const_iterator it = _data.begin();
         it != _data.end(); ++it)
    {
        std::cout << it->first << " => " << it->second << std::endl;
    }
}
