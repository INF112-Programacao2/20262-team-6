#ifndef HERBIVORO_HPP
#define HERBIVORO_HPP
#include "animal.hpp"
class Herbivoro: public Animal{

protected:
    int get_tipo_alimento() const override;
    
public:

    Herbivoro(int x, int y);

    int get_tipo() const override;

    ~Herbivoro();
};
#endif