#include "../includes/Zombie.hpp"
#include <iostream>

Zombie::Zombie() : name("Unnamed") {} 
Zombie::Zombie(std::string n) : name(n) {}
Zombie::~Zombie()
{
    std::cout << name << " is destroyed\n";
}
void Zombie::announce()
{
    std::cout << name << ": BraiiiiiiinnnzzzZ...\n";
}
void Zombie::setName(std::string n) { name = n; }
