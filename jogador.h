#ifndef JOGADOR_H
#define JOGADOR_H

#include <string>
#include "carta.h"

class Territorio;

class Jogador {
    private:
        std::string nome;  //nome do jogador
        int qtTerritorios;  //quantidade de territórios que o jogador tem
        Territorio** territoriosPossuidos;  //array de ponteiros para os territórios que o jogador tem
        int capacidadeTerritorios;  //tamanho alocado do array
        std::string objetivo;  //ponteiro para o objetivo do jogador
    public:
        //constutor
        Jogador(std::string nome, std::string objetivoInicial);
        //destrutor
        ~Jogador();
        //gets
        Territorio** getTerritoriosPossuidos() const; //para acessar o array
        std::string getNome() const;  //retorna o nome do jogador
        int getNumTerritorios() const;  //retorna o número de territórios
        std::string getObjetivo() const;  //retorna o oobjetivo (carta)
        //outros métodos
        bool adicionarTerritorio(Territorio* territorio, int numExercitos);  //recebe como parâmetros a quantidade de exércitos e o território
        bool removerTerritorio(Territorio* territorio);  //usado quando um território é conquistado por outro jogador.
        bool checarVitoria() const;  //verifica se o jogador cumpriu seu objetivo (deve ser chamado pela classe Jogo)
        void expandirTerritorios();  //para alocar e desalocar memória de forma segura
};

#endif