#ifndef EXERCITOTERRESTRE_H
#define EXERCITOTERRESTRE_H

#include <string>
#include "exercito.h"

class ExercitoTerrestre : public Exercito {
    public:
        //construtor
        ExercitoTerrestre(const std::string& nome, Jogador* dono);
        //destrutor
        ~ExercitoTerrestre();
        bool ataque(Territorio* origem, Territorio* destino) override; //método virtual
};
#endif