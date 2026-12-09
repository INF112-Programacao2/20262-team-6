#include "carnivoro.hpp"

Carnivoro::Carnivoro(int x, int y) : Animal(x, y) {}

int Carnivoro::get_tipo() const {
    return 3; 
} // Define o tipo do Carnívoro (Carnivoro=3)

int Carnivoro::get_tipo_alimento() const {
    return 4; 
} // Define o tipo de alimento do Carnívoro (Herbivoro=4)


Carnivoro::~Carnivoro() {} //Destrutor