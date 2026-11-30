#include "ser.hpp"
#include "celula.hpp"
#include "grid.hpp"
#include <random>


Ser::Ser(int x, int y)
    : Celula(x, y), _energia(100), _idade(0),
      _qtd_filhos(0), _regras(""),
      _quer_reproduzir(false), _posi_filho(x, y)
{
}

Ser::~Ser(){
}

// Procura na copia 3x3 todas as casas que servem e sorteia uma delas.
// tipo = 0 procura casa vazia; qualquer outro valor procura uma celula daquele tipo.
// Devolve false se nenhuma casa serve.
// Se achou, i_escolhido e j_escolhido recebem a posicao NA COPIA (0 a 2).
bool Ser::sortear_vizinho(Grid *grid, int tipo_procurado, int &i_escolhido, int &j_escolhido)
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

void  Ser::set_qtd_filhos(int qtd){
    this->_qtd_filhos = qtd;
}
void Ser::set_idade(int qtd){
    this->_idade = qtd;
}

void Ser::set_energia(int qtd){
    this->_energia = qtd;
}

int  Ser::get_qtd_filhos(){
    return this->_qtd_filhos;
}
int Ser::get_idade(){
    return this->_idade;
}
int Ser::get_energia(){
    return this->_energia;
}
std::string Ser::get_regras(){
    return this->_regras;
}

int Ser::get_tipo() const
{
    return 0; //ser generico
}

bool Ser::sortear_vizinho(Grid *subgrid, int tipo_procurado, int &i_escolhido, int &j_escolhido)
{
    //guarda todas as casas que servem, para sortear só no fim
    int opcoes_i[8], opcoes_j[8]; //no máximo 8 vizinhos
    int qtd = 0;

    for(int i = 0; i <= 2; i++)
        for(int j = 0; j <= 2; j++)
        {
            //o centro do subgrid é o proprio ser
            if(i == 1 && j == 1)
                continue;

            Celula *vizinha = subgrid->get_celula(i, j);
            bool serve;
            if(tipo_procurado == VAZIO)
                //célula livre é nullptr no grid
                serve = (vizinha == nullptr);
            else
                serve = (vizinha != nullptr && vizinha->get_tipo() == tipo_procurado);

            if(serve)
            {
                opcoes_i[qtd] = i;
                opcoes_j[qtd] = j;
                qtd++;
            }
        }

    if(qtd == 0)
        return false;

    int sorteado = rand() % qtd; // sorteia um numero entre 0 e qtd-1
    i_escolhido = opcoes_i[sorteado];
    j_escolhido = opcoes_j[sorteado];
    return true;
}

bool Ser::sortear_posi_filho(Grid *subgrid)
{
    int i, j;
    if(!sortear_vizinho(subgrid, VAZIO, i, j))
        return false;

    // a posicao real do filho é a posicao do ser mais o deslocamento dentro do subgrid
    _posi_filho = Posicao(get_position().get_x() + (i - 1),
                          get_position().get_y() + (j - 1));
    _quer_reproduzir = true;
    return true;
}

bool Ser::pode_reproduzir() const
{
    //energia minima padrao
    return _energia >= 60;
}

void Ser::pagar_reproducao()
{
    //custo padrao
    set_energia(get_energia() / 2);
}

bool Ser::tentar_reproduzir(Grid *subgrid)
{
    //falta energia
    if(!pode_reproduzir())
        return false;

    //nao gasta energia nem conta filho
    if(!sortear_posi_filho(subgrid))
        return false;

    pagar_reproducao();
    set_qtd_filhos(get_qtd_filhos() + 1);
    return true;
}

void Ser::atualizar(Grid *grid)
{
    this->set_idade(get_idade() + 1);
    this->set_energia(get_energia() - 1);
}

bool Ser::reproduzir()
{
    if(this->_quer_reproduzir){
        //evita reproducao continua
        this->_quer_reproduzir = false;
        return true;
    }
    return false;
}

Posicao Ser::get_posi_filho() const
{
    return this->_posi_filho;
}