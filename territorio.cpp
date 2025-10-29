#include "Territorio.h"
#include <iostream>

//construtor
Territorio::Territorio(std::string nome, int maxFronteiras) {
    // inicialização dos atributos
    this->_nome = nome;
    this->_qtExercito = 0;  // começa em zero
    this->_dono = nullptr;  // começa sem dono
    this->_qtFronteiras = 0; // nenhum fronteira adicionada ainda
    this->_capacidadeFronteiras = (maxFronteiras > 0) ? maxFronteiras : 1; // capacidade inicial
    // Alocação de Memória
    this->fronteiras = new Territorio*[this->_capacidadeFronteiras];
    // inicializa como nullptr
    for (int i = 0; i < this->_capacidadeFronteiras; i++) this->fronteiras[i] = nullptr;
}
Territorio::~Territorio() {
    //desalocação de Memória
    delete[] this->fronteiras;  //libera memória alocada por new
    this->fronteiras = nullptr; 
}
//gets
std::string Territorio::getNome() const {
    return this->_nome;  //retorna o nome território
}
int Territorio::getExercitos() const {
    return this->_qtExercito;  //retorna a quantidade de exércitos
}
Jogador* Territorio::getDono() const {
    return this->_dono;  //retorna o ponteiro para o dono
}
Territorio** Territorio::getFronteiras() const {
    return this->fronteiras;  //retorna o array de ponteiros de fronteira
}
//sets
void Territorio::setNome(const std::string& novoNome) {
    this->_nome = novoNome;  //atualiza o nome território
}
void Territorio::setDono(Jogador* novoDono) {
    this->_dono = novoDono;  //define o novo dono
}
//outros métodos
void Territorio::adicionarExercitos(int t, Territorio* territorio) {
    ////usa o ponteiro passado para adicionar uma quantidade 't' de exércitos
    if (t > 0 && territorio != nullptr) {
        territorio->_qtExercito += t;
    }
}
void Territorio::removerExercitos(int t, Territorio* territorio) {
    if (t > 0 && territorio != nullptr) {
        territorio->_qtExercito -= t;
        
        //regra de ocupação: o território deve manter pelo menos 1 exército.
        if (territorio->_qtExercito < 0) {
            territorio->_qtExercito = 0; 
            //a conquista do território é tratada pela classe Jogo.
        }
    }
}
void Territorio::adicionarFronteira(Territorio* fronteira) {
    if (fronteira == nullptr) return;
    // verifica se a capacidade foi atingida
    if (this->_qtFronteiras >= this->_capacidadeFronteiras) {
        // Realocar: Criar novo array com o dobro do tamanho
        int novoMax = this->_capacidadeFronteiras * 2;
        Territorio** novoArray = new Territorio*[novoMax];

        // Copiar os ponteiros antigos para o novo array
        for (int i = 0; i < this->_qtFronteiras; i++) {
            novoArray[i] = this->fronteiras[i];
        }
        // inicializa o resto como nullptr
        for (int i = this->_qtFronteiras; i < novoMax; i++) novoArray[i] = nullptr;

        delete[] this->fronteiras;  // deleta o array antigo
        // atualiza os ponteiros e capacidade
        this->fronteiras = novoArray;
        this->_capacidadeFronteiras = novoMax;
    }
    // adiciona o novo território no próximo índice livre
    this->fronteiras[this->_qtFronteiras] = fronteira;
    this->_qtFronteiras++;
}
bool Territorio::eFronteira(const Territorio* territorioAlvo) const {
    if (territorioAlvo == nullptr) 
        return false;
    else {
        for (int i = 0; i < this->_qtFronteiras; i++) {
            // compara o endereço de memória dos ponteiros
            if (this->fronteiras[i] == territorioAlvo) {
                return true;  // fronteira encontrada
            }
        }
        return false;  // não é fronteira
    }
}