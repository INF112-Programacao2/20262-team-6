#include "planta.hpp"
#include "posicao.hpp"
#include "ser.hpp"
#include "grid.hpp"
#include <iostream> 

int GASTO_REPRODUCAO_PLANTA = 2; //energia gasta para reproduzir a planta

Planta::Planta(int x, int y):
    Ser(x, y){_energia = 2;};

void Planta::atualizar(Grid *grid){ 
    set_energia(get_energia()+1); //aumenta a energia da planta a cada ciclo
    set_idade(get_idade()+1);

    if(_energia<2 + GASTO_REPRODUCAO_PLANTA) 
        return;

    if(_energia >= 2 + GASTO_REPRODUCAO_PLANTA){  
        //procura uma celula vazia ao redor da planta para colocar a nova planta  
        int i, j;
        _quer_reproduzir = sortear_vizinho(grid, VAZIO, i, j);  
        if(_quer_reproduzir){
            _posi_filho = Posicao(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));  
            pagar_reproducao(); //reduz a energia da planta apos a reproducao
        }
    }
    
    //se, ao olhar todo o grid, nao tiver celulas disponiveis, reseta a energia;
    set_energia(2);
};

int Planta::get_tipo() const{
    return 1; //retorna o tipo da celula
};

Planta::~Planta(){};