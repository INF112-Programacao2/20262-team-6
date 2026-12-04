#ifndef ANIMAL_HPP
#define ANIMAL_HPP
#include "ser.hpp"

class Animal : public Ser
{
protected:
    int _qtd_celulas_comidas;
    
    void set_qtd_celulas_comidas(int qtd);

    bool alimentar(Grid *grid);

    bool andar(Grid *grid);
public:

    Animal (int x, int y);

    virtual void atualizar(Grid *grid) override;

    int get_qtd_celulas_comidas();

   virtual ~Animal();
};
#endif
