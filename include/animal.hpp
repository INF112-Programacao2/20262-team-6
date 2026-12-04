#ifndef ANIMAL_HPP
#define ANIMAL_HPP
#include "ser.hpp"

class Animal : public Ser
{
protected:
    int _qtd_celulas_comidas;

    void set_qtd_celulas_comidas(int qtd);

    // tipo da celula que este animal come (planta = 1, herbivoro = 4)
    virtual int get_tipo_alimento() const = 0;

    // procura alimento ao redor; se achar, ganha energia e "vai" para a casa dele
    bool alimentar(Grid *grid);
    // procura casa vazia ao redor; se achar, vai para ela e gasta energia
    bool andar(Grid *grid);

public:
    Animal(int x, int y);

    // prioridade do turno: reproduzir > comer > andar (apenas uma acao por turno)
    virtual void atualizar(Grid *grid) override;

    int get_qtd_celulas_comidas() const;

    virtual ~Animal();
};
#endif