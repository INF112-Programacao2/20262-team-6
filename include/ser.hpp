#ifndef SER_HPP
#define SER_HPP
#include "celula.hpp"
class Ser : public Celula{
protected:
    int _energia, _idade, _qtd_filhos;
    const std::string _regras;
    //as derivadas marcam true no atualizar() quando querem se reproduzir
    bool _quer_reproduzir;
    //onde o filho deve nascer
    Posicao _posi_filho;
    void set_qtd_filhos(int qtd);
    void set_idade(int qtd);
    void set_energia(int qtd);

    //usado para procurar a célula livre, porque 0 já e o tipo do ser generico
    static constexpr int VAZIO = -1;

    //consulta no subgrid as casas do tipo pedido e sorteia uma delas
    bool sortear_vizinho(Grid *subgrid, int tipo_procurado, int &i_escolhido, int &j_escolhido);

    //sorteia uma casa livre do subgrid e guarda nela a posicao do filho
    //nao cria o filho
    bool sortear_posi_filho(Grid *subgrid);

    virtual bool pode_reproduzir() const;
    virtual void pagar_reproducao();

public:
    Ser(int x, int y);

    int get_qtd_filhos();
    int get_idade();
    int get_energia();
    std::string get_regras();
    //ser generico e o tipo 0; as derivadas sobrescrevem com o proprio tipo
    virtual int get_tipo() const override;
    virtual void atualizar(Grid *grid);

    //igual para todas as especies
    bool tentar_reproduzir(Grid *subgrid);

    //retorna true uma unica vez quando o ser quer ter um filho
    bool reproduzir();
    Posicao get_posi_filho() const; // caso se reproduza

    bool sortear_vizinho(Grid *grid, int tipo_procurado, int &i_escolhido, int &j_escolhido);

    ~Ser();
};
#endif