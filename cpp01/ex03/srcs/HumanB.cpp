#include <iostream>
#include "../includes/HumanB.hpp"

HumanB :: HumanB(std::string name) : name(name){}

void HumanB::setWeapon(Weapon &weapon) {
	this->weapon = &weapon;
}

void HumanB::attack(void) {
	std :: cout << this->name << " attacks using their " << weapon->getType() << std :: endl;
}