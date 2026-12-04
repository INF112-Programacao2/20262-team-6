#ifndef CARNIVORO_HPP
#define CARNIVORO_HPP
#include "animal.hpp"
class Carnivoro : public Animal
{
protected:
    int get_tipo_alimento() const override;
    
public:

    Carnivoro(int x, int y);

    int get_tipo() const overrride;

    ~Carnivoro();
};
#endif