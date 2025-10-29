#ifndef TERRITORIO_H
#define TERRITORIO_H

#include <string>
#include "jogador.h"

class Territorio {
    private:
        std::string _nome;  //nome do território
    int _qtFronteiras; // número atual de fronteiras adicionadas
    int _capacidadeFronteiras; // capacidade alocada para o array de fronteiras
        int _qtExercito;  //quantidade de exércitos naquele território
        Jogador* _dono;  //ponteiro para o jogador que possui o território
        Territorio** fronteiras;  //array de ponteiros para os territórios fronteiriços
    public:
        //construtor que inicializa o nome, a capacidade de fronteiras e aloca memória
        Territorio(std::string nome, int maxFronteiras); 
        // Destrutor: desaloca a memória de fronteiras
        ~Territorio();

        //métodos get
        std::string getNome() const;  //retorna o nome do território
        int getExercitos() const;    //retorna a quantidade de exércitos naquele territ´orio
        Jogador* getDono() const;   //retorna o dono daquele território
        Territorio** getFronteiras() const;  //retorna o array de ponteiros que representa as fronteiras daquele território

        //métodos set
        void setNome(const std::string& novoNome);  //atualiza o nome do território
        void setDono(Jogador* novoDono); // Adicionado conforme o requisito de dono
        
        //outros métodos
        void adicionarExercitos(int t, Territorio* territorio);
        void removerExercitos(int t, Territorio* territorio);
        //adiciona uma fronteira
        void adicionarFronteira(Territorio* fronteira); 
        //método auxiliar para verificar se um território é fronteira
        bool eFronteira(const Territorio* territorioAlvo) const; 
};

#endif