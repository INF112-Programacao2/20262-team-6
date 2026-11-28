#include "herbivoro.hpp"
#include "ser.hpp"
#include "grid.hpp"

Herbivoro::Herbivoro(int x, int y) : Ser(x, y) {
    set_energia(40); 

    _qtd_celulas_comidas = 0;
}

int Herbivoro::get_qtd_celulas_comidas(){
    return _qtd_celulas_comidas;
}

int Herbivoro:: get_tipo() const{
    return 4; //tipo do herbivoro = 4
}


// O herbivoro esta sempre no centro (1,1) e get_position() devolve a posicao REAL.
bool Herbivoro::reproduzirHerbivoro(Grid *grid){
    if (get_energia() < 60)
        return false;

    // procura uma casa vazia na vizinhanca para o filho nascer
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {

            if (grid->get_celula(i, j) == nullptr) {
                int filho_x = get_position().get_x() + (i - 1);
                int filho_y = get_position().get_y() + (j - 1);

                // o controlador le isso e cria o filho no grid real
                _quer_reproduzir = true;
                _posi_filho = Posicao(filho_x, filho_y);

                // perde metade da energia
                set_energia(get_energia() / 2);
                set_qtd_filhos(get_qtd_filhos() + 1);
                return true;
            }
        }
    }
    return false;
}

bool Herbivoro::alimentar(Grid *grid){
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {

            Celula* vizinha = grid->get_celula(i, j);
            if (vizinha != nullptr && vizinha->get_tipo() == 1) { // achou uma planta
                // come a planta (ganha energia)
                set_energia(get_energia() + 20);
                _qtd_celulas_comidas++;

                int destino_x = get_position().get_x() + (i - 1);
                int destino_y = get_position().get_y() + (j - 1);

                // o controlador ve que a posicao mudou, apaga a planta e move o herbivoro
                set_position(destino_x, destino_y);
                return true;
            }
        }
    }
    return false;
}

bool Herbivoro::andar(Grid *grid){
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (i == 1 && j == 1) continue; // ele mesmo

            if (grid->get_celula(i, j) == nullptr) { // casa vazia
                int destino_x = get_position().get_x() + (i - 1);
                int destino_y = get_position().get_y() + (j - 1);

                // o controlador ve que a posicao mudou e move o herbivoro
                set_position(destino_x, destino_y);
                set_energia(get_energia() - 2); // andar gasta 2 de energia
                return true;
            }
        }
    }
    return false;
}

void Herbivoro::atualizar(Grid *grid) {
    
    //Atualiza a idade e a energia
    Ser::atualizar(grid);

    if (get_energia() <= 0) {  ///Se a energia chegar a 0, ele morre
        return; 
    }
    
    bool alimentou = false;   
    bool reproduziu = false;
    bool andou = false;

    // a prioridade  é reproduzir, depois comer, e por ultimo andar 
    //ele executa apenas 1 ação por turno.
    //se não se reproduziu, tenta comer, e se comer ganha 20 de energia
    // se n comeu, tenta se locomover e gasta 2 de energia   

    if (reproduzirHerbivoro(grid)) return;
    if (alimentar(grid)) return;
    andar(grid);

} 

Herbivoro::~Herbivoro(){}
