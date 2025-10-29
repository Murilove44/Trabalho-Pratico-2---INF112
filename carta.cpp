#include "carta.h"

//construtor
Carta::Carta(const std::string& descricaoObjetivo) {
    this-> objetivo = descricaoObjetivo;
}
//destrutor
Carta::~Carta(){};
//get
std::string Carta::getObjetivo() const {  //método get para retornar o objetivo
    return objetivo;
}
//set
void Carta::setObjetivo(const std::string& novoObjetivo){
    this-> objetivo = novoObjetivo;  //atualizando o objetivo
}