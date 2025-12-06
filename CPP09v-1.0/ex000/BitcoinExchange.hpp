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
        std::map<std::string, float> _data;

    public:
        BitcoinExchange(const std::string &dataFilename,
                        const std::string &inputFilename);
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void    storeData(const std::string &dataFilename);
        void    processInput(const std::string &inputFilename);
        void    printData() const;
};

#endif
