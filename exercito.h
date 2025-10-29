#ifndef EXERCITO_H
#define EXERCITO_H

#include <string>
#include "territorio.h"
#include "continente.h"
#include "jogador.h"
#include "carta.h"

class Exercito{
    private:
        std::string _nome;  //nome do exército
        Jogador* _dono;  //dono do exercito
    public:
        //construtor
        Exercito(const std::string& nome, Jogador* dono);
        //destrutor
        virtual ~Exercito();  //destrutor virtual, muito importante para herança

        //gets
        std::string getNome() const;  //retorna o nome do exército
        Jogador* getDono() const;  //retorna o ponteiro para o jogador dono do exército

        //sets
        void setDono(Jogador* novoDono);  //define um novo jogador como dono do exército
        void setNome(const std::string& novoNome);  //define um novo nome para o exército

        //métodos de ação
        int rolarDado() const;  //gera 2 n´umeros aleat´orios entre 1 e 6, cada um representando o ataque e defesa
        virtual bool ataque(Territorio* origem, Territorio* destino) = 0;  //receberá os territórios de origem/destino como parametros e implementará a lógica de combate e conquista
};

#endif