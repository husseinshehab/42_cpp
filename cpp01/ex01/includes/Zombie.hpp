#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP
#include <string>

class Zombie {
private:
    std::string name;

public:
    Zombie();                    // default constructor
    Zombie(std::string n);       // constructor with name
    ~Zombie();

    void announce();
    void setName(std::string n);
};


Zombie* zombieHorde(int N, std::string name[]);

#endif
