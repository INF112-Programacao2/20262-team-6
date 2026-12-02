#include "carnivoro.hpp"
#include "grid.hpp"

// Construtor: posicao e energia incial
Carnivoro::Carnivoro(int x, int y) : Ser(x, y) {
    set_energia(40); // Começa com energia abaixo de 60 para não reproduzir logo no inicio

    set_qtd_celulas_comidas(0);
}

void Carnivoro::set_qtd_celulas_comidas(int qtd){
    this-> _qtd_celulas_comidas = qtd;
} 

int Carnivoro::get_qtd_celulas_comidas(){
    return _qtd_celulas_comidas;
}


int Carnivoro::get_tipo() const {
    return 3; 
} // Define o tipo do Carnívoro (Carnivoro=3)

bool Carnivoro::reproduzirCarnivoro(Grid *grid){
    if (get_energia() < 60)
        return false;

    int i, j;
    if (!sortear_vizinho(grid, VAZIO, i, j)) // procura casa vazia
        return false;

    _quer_reproduzir = true;
    // O carnivoro esta sempre no centro (1,1) e get_position() devolve a posicao REAL.
    _posi_filho = Posicao(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    set_energia(get_energia() / 2);
    set_qtd_filhos(get_qtd_filhos() + 1);
    return true;
}

bool Carnivoro::alimentar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, 4, i, j)) // procura herbivoro, tipo 4
        return false;

    set_energia(get_energia() + 20);
    _qtd_celulas_comidas++;

    // o controlador ve que a posicao mudou, apaga a planta e move o herbivoro
    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    return true;
}

bool Carnivoro::andar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, VAZIO, i, j)) // procura casa vazia 
        return false;

    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    set_energia(get_energia() - 2);
    return true;
}


void Carnivoro::atualizar(Grid *grid) {
    Ser::atualizar(grid); // Atualização (idade +=1 e energia-=1)
   
    if (get_energia() <= 0) {
        return; // Se a energia chegou a 0, ele morre
    }

    //bool alimentou = false;   
    //bool reproduziu = false;
    //bool andou = false;//
    //criar nova classe animal.hpp
    // a prioridade  é reproduzir, depois comer, e por ultimo andar 
    //ele executa apenas 1 ação por turno.
    //se não se reproduziu, tenta comer, e se comer ganha 20 de energia
    // se n comeu, tenta se locomover e gasta 2 de energia  *// 

    if (reproduzirCarnivoro(grid)) 
        return;

    if (alimentar(grid)) 
        return;

    andar(grid);
}
Carnivoro::~Carnivoro() {} //Destrutor