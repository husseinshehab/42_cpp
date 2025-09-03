
#include <iostream> // cin, cout, endl
#include <string> // string class
#include <cstdlib> // exit() && EXIT_* macros
#include <stdio.h> // clearerr()
#include "PhoneBook.hpp"


static inline bool isInputValid(const std::string& input) {
    return input == "ADD" || input == "SEARCH" || input == "EXIT";
}

void printWelcome(void)
{
    std :: cout << "*-------------------------------------------*\n"
            "|                                           |\n"
            "*-------------------------------------------*" << std :: endl;
}

std::string getInput(void)
{
    std::string input;

    while (1)
    {
        std :: cout << "pb> ";
        getline(std :: cin, input);
        if (std :: cin.eof() == true)
        {
            std :: cin.clear();
            clearerr(stdin);
        }
        if (!input.empty() && isInputValid(input))
            break;
        std :: cin.clear();
        std :: cout << "Please insert a valid input" << std :: endl;
    }
    return input;
}

int main(void)
{
    PhoneBook pb;
    std::string input;

    printWelcome();
    while (1)
    {
        input = getInput();
        if (input == "ADD")
            pb.addContact();
        else if (input == "SEARCH")
            pb.searchContact();
        else
        {
            std :: cout << "See ya later aligator!" << std :: endl;
            return EXIT_SUCCESS;
        }
    }
    return EXIT_SUCCESS;
}
