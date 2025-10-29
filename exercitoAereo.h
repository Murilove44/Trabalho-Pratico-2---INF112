#ifndef EXERCITOAEREO_H
#define EXERCITOAEREO_H

#include "exercito.h"

class ExercitoAereo : public Exercito {
    private:
        std::string _nome;
        Jogador* _dono;
    public:
        //construtor
        ExercitoAereo(const std::string& nome, Jogador* dono);
        //destrutor
        ~ExercitoAereo();
        //implementando o método virtual
        bool ataque(Territorio* origem, Territorio* destino) override;
};

#endif