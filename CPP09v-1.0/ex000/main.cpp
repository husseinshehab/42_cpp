#include "BitcoinExchange.hpp"

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    // Subject says database is provided (usually "data.csv")
    const std::string dataFile  = "data.csv";
    const std::string inputFile = argv[1];

    BitcoinExchange btc(dataFile, inputFile);
    return 0;
}
