#include "herbivoro.hpp"

Herbivoro::Herbivoro(int x, int y) : Animal(x, y) {}

int Herbivoro::get_tipo() const {
    return 4; 
} // Define o tipo do herbivoro

int Herbivoro::get_tipo_alimento() const {
    return 1; 
} //alimento do herbivoro(planta = 1)


Herbivoro::~Herbivoro() {} //Destrutor