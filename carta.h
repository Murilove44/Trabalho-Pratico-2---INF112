#ifndef CARTA_H
#define CARTA_H

#include <string>

class Carta {
    private:
        std::string objetivo;  //objetivo a ser exibido na carta
    public:
        //construtor
        Carta(const std::string& descricaoObjetivo = "");
        //destrutor
        ~Carta();
        //get
        std::string getObjetivo() const;  //retorna o objetivo
        //set
        void setObjetivo(const std::string& novoObjetivo); //atualiza o objetivo
};

#endif