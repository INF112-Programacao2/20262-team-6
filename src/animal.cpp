#include "animal.hpp"
#include "grid.hpp"

Animal::Animal(int x, int y)
    : Ser(x, y), _qtd_celulas_comidas(0)
{
    set_energia(40);
}

void Animal::set_qtd_celulas_comidas(int qtd){
    this->_qtd_celulas_comidas = qtd;
}

int Animal::get_qtd_celulas_comidas() const{
    return this->_qtd_celulas_comidas;
}

bool Animal::alimentar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, get_tipo_alimento(), i, j)) // procura o alimento
        return false;

    if (get_tipo_alimento() == 1)  
        set_energia(get_energia() + 10); //energia que o herbivoro ganha ao alimentar
    else                            
        set_energia(get_energia() + 20);//energia que o carnivoro ganha ao alimentar
    set_qtd_celulas_comidas(get_qtd_celulas_comidas() + 1);

    // o controlador ve que a posicao mudou, apaga o alimento e move o animal
    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));
    return true;
}

bool Animal::andar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, VAZIO, i, j)) // procura casa vazia
        return false;

    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));
    set_energia(get_energia() - 1);
    return true;
}

void Animal::atualizar(Grid *grid){
    // idade += 1 e energia -= 1
    Ser::atualizar(grid);

    // sem energia o animal morre (o controlador remove do grid)
    if (get_energia() <= 0)
        return;

    // reproducao reaproveita Ser::tentar_reproduzir (energia >= 60, custo = metade)
    if (tentar_reproduzir(grid))
        return;

    if (alimentar(grid))
        return;

    andar(grid);
}

Animal::~Animal() {}