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
#ifndef HERBIVORO_HPP
#define HERBIVORO_HPP
#include "ser.hpp"
class Herbivoro : public Ser
{
private:
    int _qtd_celulas_comidas;
    void set_qtd_celulas_comidas(int qtd);

public:
    //lembrar de atualizar o _tipo
    Herbivoro(int x, int y);

    virtual void atualizar(Grid *grid) override;

    int get_qtd_celulas_comidas();
    
    ~Herbivoro();
};
#endif