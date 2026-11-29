#ifndef HERBIVORO_HPP
#define HERBIVORO_HPP
#include "ser.hpp"
class Herbivoro : public Ser
{
private:

    int _qtd_celulas_comidas;
    void set_qtd_celulas_comidas(int qtd); 

    bool reproduzirHerbivoro(Grid *grid);
    bool alimentar(Grid *grid);
    bool andar(Grid *grid);
    bool sortear_vizinho(Grid *grid, int tipo, int &i_escolhido, int &j_escolhido);

public:

    Herbivoro(int x, int y);

    virtual void atualizar(Grid *grid) override;

    int get_qtd_celulas_comidas();

    int get_tipo() const;

    ~Herbivoro();
};
#endif