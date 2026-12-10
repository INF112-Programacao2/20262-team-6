# Sistema de Simulação de Ecossistema/Jogo da Vida Multi-Espécies

Sistema de simulação de um ecossistema baseado no modelo de **Autômato Celular**, e desenvolvido em C++ para a disciplina de **Programação II (inf112)**.

O código foi inspirado no **Jogo da Vida de John Conway** (*John Conway's Game of Life*), no entanto, serão abordados diferentes seres vivos e como eles interagem entre si num ambiente determinístico.

O projeto permite criar, carregar, editar e simular um ambiente composto por diferentes tipos de células, observando suas interações e evolução ao longo de uma quantidade X de ciclos.

![Exemplo de Simulação do Jogo da Vida de Conway](msc/readmeexample.gif)

# Sumário

- [Sobre o Sistema](#sobre-o-sistema)
- [Funcionalidades](#funcionalidades)
- [Compilação](#compilação)
- [Arquitetura](#arquitetura)
- [Arquivos de entrada](#arquivos-de-entrada)
- [Interface Gráfica](#interface-gráfica)
- [Tecnologias](#tecnologias)
- [Sobre o Grupo](#sobre-o-grupo)

## Sobre o Sistema

O ambiente irá conter um grid, em que os principais tipos de células serão:

| **Classe** | **Descrição** |
|---|---|
| **Planta** | Cresce, envelhece e pode ser consumida por herbívoros. |
| **Herbívoro** | Procura plantas para se alimentar, possui condições de fome e pode se reproduzir. |
| **Carnívoro** | Procura herbívoros para se alimentar, possui condições de fome e pode se reproduzir. |
| **Parede** | Funciona como um obstáculo estático e impede a ocupação daquela posição. |

A simulação acontece em ciclos, nos quais as células atualizam seus estados de acordo com as regras definidas para o ecossistema.

## Funcionalidades

- Carregamento de um ecossistema a partir de arquivo de texto.
- Validação dos caracteres utilizados no arquivo.
- Criação e edição manual do ambiente.
- Inserção de plantas, herbívoros, carnívoros e paredes.
- Execução da simulação por ciclos.
- Avanço de um ou vários ciclos.
- Pausar e retomar a simulação.
- Visualização do estado atual do ecossistema.
- Exibição de legenda dos elementos.
- Salvamento e carregamento do estado da simulação.
- Execução de vários ciclos sem atualização da interface.

## Compilação

| **Requisito** | |
|---|---|
| **Compilador** | g++ com suporte a C++17 (testado com MinGW-w64 14.2.0) |
| **Biblioteca** | SFML 3.1.0 |
| **Build** | `make` — no Windows, `mingw32-make` |

### No Windows

1. Instale a SFML 3.1.0

* Baixe no site da SFML a versão **GCC MinGW 64-bit** compatível com o seu g++
* Extraia em `C:/SFML/SFML-3.1.0`
* Não é preciso copiar `.dll` nenhuma: o link é estático

2. Instale o MinGW-w64 e coloque no PATH do sistema

* Confira com o comando: `g++ --version`

3. Navegue até a pasta do projeto pelo terminal

* Use o comando: `mingw32-make run`
* Se a sua SFML está em outro caminho: `mingw32-make SFML=D:/caminho/da/SFML run`

### No Linux

1. Instale o pkg-config

2. Instale a SFML 3

* Confira a versão com: `pkg-config --modversion sfml-graphics`
* Se aparecer **3.x**, pode seguir
* Se aparecer **2.x** ou der erro, não serve: o `libsfml-dev` do Ubuntu 24.04
  ainda é a 2.6. Compile a SFML 3 e exporte
  `PKG_CONFIG_PATH=/usr/local/lib/pkgconfig`

3. Navegue até a pasta do projeto pelo terminal

* Use o comando: `make run`

### Comandos disponíveis (no Windows, `mingw32-make`)

| **Comando** | **O que faz** |
|---|---|
| `make` | compila e gera o executável em `build/` |
| `make clean` | apaga os arquivos gerados |

| **Modo de operação** | **O que faz** |
|---|---|
| `make run` | abre a simulação com interface gráfica |
| `make headless` | roda sem interface, gravando o save e as estatísticas |
| `make tui` | roda com uma interface de terminal estilo ASCII gravando o save e as estatísticas |

| **Argumentos** | **O que faz** |
|---|---|
| `make <modo> LOAD=<path>/<file>.txt` | carrega um arquivo com o mapa inicial |
| `make <modo> SAVE=<path>/<file>.txt` | define um arquivo de save personalizado |
| `make <modo(headless e tui)> STATS=<path>/<file>.txt` | define um arquivo de estatísticas personalizado para os modos de operação headless |
| `make <modo> DEBUG=1` | compila e roda o aplicativo com o valgrind (linux) |

### Rodar o executável direto

    ./build/jogo <modo> <entrada> <save> <estatisticas>

O modo é `gui`, `headless` ou `tui`. Exemplo:

    ./build/jogo headless in/config.txt out/save.txt out/stats.txt

No Windows o binário é `build/jogo.exe`.

## Arquitetura
(desatualizado)
[Diagrama de classes completo](msc/Diagrama_1.drawio(1)(3)(1).pdf)

## Arquivos de entrada

O ambiente pode ser definido em um arquivo de texto. A primeira linha diz quantos ciclos a simulação vai rodar, depois vem uma linha em branco e, em seguida, o desenho do grid.

Exemplo:

```
C: 100

#########
#  H    #
#   P   #
#  P  C #
#       #
#########
```

| **Caractere** | **Célula** | **Tipo** |
|---|---|---|
| `*` | Ser genérico (usado para evitar whitespace trimming) | 0 |
| `P` | Planta | 1 |
| `#` | Parede | 2 |
| `C` | Carnívoro | 3 |
| `H` | Herbívoro | 4 |
| espaço | Célula vazia | |


## Interface Gráfica

A interface gráfica é feita com a SFML e mostra a simulação acontecendo em tempo real.

A cada quadro, a interface processa os eventos, avança os ciclos que estiverem pendentes e desenha o grid.

### Teclado

| **Tecla** | **Ação** |
|---|---|
| **Espaço** | Pausa ou retoma a simulação |
| **Seta para a direita** | Avança um ciclo enquanto a simulação está pausada |
| **1 a 4** | Escolhe o tipo de célula que o mouse desenha |

### Mouse

| **Botão** | **Ação** |
|---|---|
| **Esquerdo** | Desenha a célula selecionada; arrastando, desenha várias |
| **Direito** | Apaga a célula que está sob o cursor |

### Cores

| **Célula** | **Cor** |
|---|---|
| **Planta** | Verde |
| **Herbívoro** | Amarelo |
| **Carnívoro** | Vermelho |
| **Parede** | Cinza |

## Tecnologias
| **Ferramenta** |  |
|---|---|
| **Linguagem** | C++17 |
| **Interface Gráfica** | Biblioteca SFML 3.1.0 |
| **Manipulação de Arquivos** | Biblioteca fstream |

## Sobre o Grupo
| **Nome** | **Matrícula** |
|---|---|
| Alice Santos Faria | 117261 |
| Dylan Adriel Lopes Rosales | 124676 |
| Hyara Richielli Morais | 124697 |
| Rayssa de Castro Vieira | 124664 |
| Thiago Luis de Arruda Rodrigues | 124678 |


Tarefas:

Os Arquivos .hpp foram criados em conjunto por todos os integrantes do grupo em reuniões online;

Hyara: 
Classe Herbívoro (herbivoro.hpp / herbivoro.cpp): implementação da classe Herbivoro. A primeira versão continha o comportamento do herbívoro a cada ciclo (que estavam todos dentro do metodo atualizar): envelhecer, perder energia, morrer quando a energia acaba e reproduzir, alimentar, andar (seguindo essa ordem de prioridade) com uma única ação por turno. 
Refiz a classe várias vezes conforme o projeto mudava e resolvi os problemas de lógica presentes na primeira versão:
adaptei ao modelo de vizinhança 3x3 que o controlador entrega;
separei o comportamento nos métodos reproduzir, alimentar e andar;
na versão final, simplificou a classe para herdar de Animal, já que o comportamento de Herbívoro e carnívoro seguem a mesma lógica e possuem os mesmos métodos.
Método sortear_vizinho: criei a função que olha a vizinhança 3x3, junta todas as posições que servem (vazias ou de um tipo de célula) e sorteia uma delas. Assim o ser não tem a tendendica de ir sempre para a mesma direção como acontecia dentro do for simples que eu tinha criado inicialmente. Depois coloquei método na a superclasse Ser, para todos os seres usarem. Ele é usado na reprodução (Ser e Planta) e na alimentação e no movimento (Animal).
Alimentar, andar e reproduzir: escrevi esses comportamentos primeiro no Herbívoro. Eles serviram de base para a reprodução genérica em Ser e para os métodos alimentar e andar da classe Animal, que herbívoros e carnívoros compartilham.
Classe Parede: implementei parede.cpp (construtor, get_tipo = 2 e um atualizar que não faz nada, porque a parede não se move, ela se mantém estática durante a simulação).
Diagrama de classes: diagrama inicial do projeto (PDF do draw.io) e o diagrama UML atualizado da versão final.

Dylan:
Classe Grid (grid.hpp / grid.cpp): implementei a estrutura que representa o ambiente como uma matriz de ponteiros para células. A classe permite inserir e consultar células, 
verificar se uma posição está dentro dos limites, mover células e obter um subgrid de vizinhança, criando uma cópia das redondezas do alvo. Nas posições fora dos 
limites do ambiente, o subgrid gerado pelo metodo considera paredes, impedindo que sejam tratadas como espaços vazios. Também mantém a contagem de ciclos e calcula a 
quantidade de seres vivos. 
Classe Planta (planta.hpp / planta.cpp): implementei a classe Planta, derivada de Ser. A cada ciclo, a planta envelhece e recupera energia. Ao 
atingir energia suficiente, sorteia uma posição vazia na vizinhança para se reproduzir e gasta energia nesse processo.
Classe ControladorSimulacao (controlador_simulacao.hpp / controlador_simulacao.cpp): implementei a classe responsável por coordenar a simulação no Grid. Ela atualiza as 
células, aplica seus movimentos, remove seres que morreram e cria os filhos quando há reprodução. Também permite avançar um ou vários ciclos, pausar e retomar a simulação, 
além de configurar o tempo de duração de cada ciclo.

Thiago:
classe celula (celula.cpp): implementei os metodos genericos da superclasse celula, diretamente herdados pelo ser e parede, como o construtor com iniciacao de posicao cartesiana, junto com o set e get para essa informacao.

Hierarquia de gerenciamento de arquivos(gerenciador_de_arquivos/_io/_load/_save): implementei o sistema usado para a leitura e escrita (polimorfica entre stats e save), incluindo sistemas como buffers de texto e de estatisticas dinamicamente alocados, tratamento para entradas incompativeis com o parser e sua legenda pré definida, além do setup do ecossistema explicitado pelo arquivo no sistema geral.

modo headless (interface_headless): implementei ambos estados de operacao em lote, a interface de terminal e o modo de simulacao silenciosa (sem output visual)

main: implementei a leitura dos argumentos colocados pelo makefile e instanciação dos devidos objetos para o modo escolhido pelo user, junto ao tratamento de qualquer excessao nao tratada internamente pelas classes

Rayssa:

Criei a estrutura inicial do repositório e parte considerável do README.

Classe ser (ser.-pp): implementei a superclasse dos demais seres, representando o tipo genérico. A reprodução acontece de forma polimórfica: o método tentar_reproduzir segue os mesmos passos para todas as espécies. As classes derivadas podem sobrescrever pode_reproduzir e pagar_reproducao, mudando a forma como a reproduçäo nelas. Optei por colocar a constante "VAZIO" para evitar confusões entre o tipo genérico do ser (0) e o vazio, representado por -1.

Interface gráfica (interface.-pp):
implementei a interface com a SFML, que herda de InterfaceIF. Ela desenha o grid em tempo real, permite desenhar células com o mouse, e alternar o que é desenhado pelas teclas 1 a 4. Também é possível pausar e despausar com o espaço. A interface tem opções clicáveis de pausa, save, avanço (passo) e load.

Makefile:
fiz o protótipo e, posteriormente, que funcionasse no Windows e no Linux.

ControladorSimulacao (controlador_simulacao.hpp):
escrevi o .hpp da classe (pausar, retomar, avançar e velocidade), que a interface gráfica usa.

Alice:

Classe Carnívoro (carnivoro.hpp / carnivoro.cpp): implementei a classe Carnivoro, derivada de Animal, definindo o identificador do tipo da célula como 3 e o tipo de alimento procurado como 4 (herbívoros). Também colaborei com a Hyara na estruturação inicial dos comportamentos compartilhados entre herbívoros e carnívoros.

Classe Animal (animal.hpp / animal.cpp): implementei a superclasse abstrata Animal posteriormente, reunindo os atributos e métodos comuns a herbívoros e carnívoros para evitar repetição de código. Nela implementei o controle de energia inicial (40) e da quantidade de células comidas, além do método atualizar seguindo a ordem de prioridade de uma única ação por turno (reproduzir, alimentar e andar) após o gasto basal de energia e verificação de morte. Também centralizei os métodos alimentar — que busca o alimento na vizinhança 3x3 e atualiza a posição e a energia ganha (+10 para plantas e +20 para herbívoros) — e andar, que sorteia uma casa vazia ao redor e desconta 1 de energia ao mover o animal.
