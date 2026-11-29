#include "herbivoro.hpp"
#include "ser.hpp"
#include "grid.hpp"
#include <cstdlib> 

Herbivoro::Herbivoro(int x, int y) : Ser(x, y) {
    set_energia(40); 

   set_qtd_celulas_comidas(0);
}

void Herbivoro::set_qtd_celulas_comidas(int qtd){
    this-> _qtd_celulas_comidas = qtd;
} 

int Herbivoro::get_qtd_celulas_comidas(){
    return _qtd_celulas_comidas;
}

int Herbivoro:: get_tipo() const{
    return 4; //tipo do herbivoro = 4
}

// Procura na copia 3x3 todas as casas que servem e sorteia uma delas.
// tipo = 0 procura casa vazia; qualquer outro valor procura uma celula daquele tipo.
// Devolve false se nenhuma casa serve.
// Se achou, i_escolhido e j_escolhido recebem a posicao NA COPIA (0 a 2).

bool Herbivoro::sortear_vizinho(Grid *grid, int tipo_procurado, int &i_escolhido, int &j_escolhido)
{
    int opcoes_i[8], opcoes_j[8]; // no maximo 8 vizinhos
    int qtd = 0; //conta quantas posições válidas foram encontradas

    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
          
            Celula* c = grid->get_celula(i, j);
            bool serve;
            
           if (tipo_procurado == 0) { // 0 significa q a gente ta procurando por celular vazia, elas estao como null no grid
                if (c == nullptr) {
                    serve = true;
                } else {
                    serve = false;
                }
            }
            else {
                if (c != nullptr && c->get_tipo() == tipo_procurado) {
                    serve = true;
                } else {
                    serve = false;
                }
            }

            if (serve) {
                opcoes_i[qtd] = i;
                opcoes_j[qtd] = j;
                qtd++;
            }
        }
    }

    if (qtd == 0)
        return false;

    int sorteado = rand() % qtd; // sorteia um numero entre 0 e qtd-1
    i_escolhido = opcoes_i[sorteado];
    j_escolhido = opcoes_j[sorteado];
    return true;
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
bool Herbivoro::reproduzirHerbivoro(Grid *grid){
    if (get_energia() < 60)
        return false;

    int i, j;
    if (!sortear_vizinho(grid, 0, i, j)) // procura casa vazia
        return false;

    _quer_reproduzir = true;
    _posi_filho = Posicao(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    set_energia(get_energia() / 2);
    set_qtd_filhos(get_qtd_filhos() + 1);
    return true;
}

bool Herbivoro::alimentar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, 1, i, j)) // procura planta, tipo 1
        return false;

    set_energia(get_energia() + 20);
    _qtd_celulas_comidas++;

    // o controlador ve que a posicao mudou, apaga a planta e move o herbivoro
    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    return true;
}

bool Herbivoro::andar(Grid *grid){
    int i, j;
    if (!sortear_vizinho(grid, 0, i, j)) // procura casa vazia, "tipo" 0 
        return false;

    set_position(get_position().get_x() + (i - 1), get_position().get_y() + (j - 1));

    set_energia(get_energia() - 2);
    return true;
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

    if (reproduzirHerbivoro(grid)) 
        return;

    if (alimentar(grid)) 
        return;

    andar(grid);

} 

Herbivoro::~Herbivoro(){}
