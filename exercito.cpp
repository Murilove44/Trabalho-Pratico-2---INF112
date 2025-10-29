#include "exercito.h"
#include "territorio.h"
#include "jogador.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

//construtor
Exercito::Exercito(const std::string& nome, Jogador* dono) {
    this-> _nome = nome;
    this-> _dono = dono;
}
//destrutor
Exercito::~Exercito() {
}
//gets
std::string Exercito::getNome() const {
    return _nome;
}
Jogador* Exercito::getDono() const {
    return _dono;
}
//sets
void Exercito::setNome(const std::string& novoNome) {
    this-> _nome = novoNome;
}
void Exercito::setDono(Jogador* novoDono) {
    this-> _dono = novoDono;
}
//rolar dado, que é um método comum a todos os tipos de exército
int Exercito::rolarDado() const {
    //gera número entre 1 e 6
    return (rand() % 6) + 1;
}