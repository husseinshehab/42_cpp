#include "../includes/Zombie.hpp"

Zombie* zombieHorde(int N, std::string names [])
{
    if (N <= 0) return 0; // or NULL
    Zombie* horde = new Zombie[N];
    for (int i = 0; i < N; i++)
        horde[i].setName(names[i]);
    return horde;
}
