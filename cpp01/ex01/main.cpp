#include <cstdlib> // EXIT_* MACROS
#include <iostream> // std::cin, std::cout, std::endl
#include <string>
#include <stdio.h>
#include "./includes/Zombie.hpp"


bool correct_number(const std::string& input)
{
    return !input.empty() && input.find_first_not_of("0123456789") == std::string::npos;
}


int main() {
    std ::string N ;
    do{
        std :: cout << "How many zombies do llike to have ?: " << std::endl;
        getline(std::cin , N);
    }while(!correct_number(N));
    int num = atoi(N.c_str());
    std::string* zombies_names = new std::string[num];
    int i = 0;
    while(i < num)
    {
        std :: cout << "Name the Zombie " << i <<": ";
        getline(std :: cin, zombies_names[i]);
        i++;
    }
    Zombie* horde = zombieHorde(num, zombies_names);


    for (int i = 0; i < num; i++)
        horde[i].announce();
    delete[] horde; // free memory
    delete[] zombies_names;

    return 0;
}
