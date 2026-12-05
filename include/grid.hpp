#ifndef GRID_HPP
#define GRID_HPP
#include "celula.hpp"

class Celula;

class Grid
{
private:
    Celula ***_grid;
    int _largura,_altura,_ciclos,_seres_vivos;
public:
    Grid(int tamanho);
    Grid(int largura,int altura);

    void set_celula(int tipo, int x, int y);
    Celula* get_celula(int x, int y) const;
    //verifica se a posicao (x,y) é valida dentro do grid
    bool is_valid(int x, int y);
    //recebe posicao da celula e o raio de visao dela
    Grid *get_grid(Posicao &posicao, int visao);

    int get_seres_vivos() const;
    int get_largura() const;
    int get_altura() const;
    int get_ciclos() const;
    void passar_ciclo();
    void set_seres_vivos(int qtd);
    void mover_celula(int x_antigo, int y_antigo, int x_novo, int y_novo);

    void atualizar_posicao(Posicao &posicao);

    ~Grid();
};
#endif