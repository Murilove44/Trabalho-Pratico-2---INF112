#ifndef CONTINENTE_H
#define CONTINENTE_H
#include "territorio.h"

#include <string>

class Continente {
    private:
        std::string _nome;  //nome do continente
        int _qtTerritorio;  //quantidade de territorios naquele continente
        Territorio** territorios;  //array de ponteiros para os territórios
        int territoriosAtuais;  //quantos territórios o jogador tem
    public:
        //construtor
        Continente(std::string nome, int qtTerritorio);
        //destrutor
        ~Continente();
        //gets
        Territorio** getTerritorios() const; //retorna o array de ponteiros
        std::string getNome() const; //retorna o nome do continente
        int getQuantidadeTerritorios() const;  //retorna o número máximo de territórios
        int getTerritoriosAtuais() const; //retorna o número de territórios atualmente no continente
        //sets
        void setNome(const std::string& novoNome);
        //outros métodos
        void adicionarTerritorio(Territorio* territorio); //recebe como parâmetro o território a ser adicionado no continente
        void removerTerritorio(Territorio* territorio);   //recebe como parâmetro o território a ser removido do continente
};

#endif