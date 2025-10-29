#include "continente.h"
#include <iostream>

//construtor
Continente::Continente(std::string nome, int qtTerritorio){
    this-> _nome = nome;
    this-> _qtTerritorio = qtTerritorio;
    this-> territoriosAtuais = 0;
    this-> territorios = new Territorio*[qtTerritorio]; //aloca o array de ponteiros para territórios
    //inicializa todos os ponteiros como nullptr
    for(int i = 0; i < qtTerritorio; i++) {
        territorios[i] = nullptr;
    }
}
//destrutor
Continente::~Continente(){
    delete[] territorios; //desaloca o array de ponteiros
}
//gets
std::string Continente::getNome() const { //retorna o nome do continente.
    return _nome;
}
//sets
void Continente::setNome(const std::string& novoNome) {
    this->_nome = novoNome;
}
void Continente::adicionarTerritorio(Territorio* territorio) {
    //verificando se ainda tem espaço no array
    if(territoriosAtuais >= _qtTerritorio) {
        std::cerr << "ERRO: O continente " << _nome << " ja esta cheio!\n";
        return;
    }
    //verificando se o ponteiro é válido
    if(territorio == nullptr) {
        std::cerr << "ERRO: Tentativa de adicionar territorio nulo!\n";
        return;
    }
    //e por fim, adicionando o território na primeira posição disponível
    territorios[territoriosAtuais] = territorio;
    territoriosAtuais++;
}
//agora, remover Território:
void Continente::removerTerritorio(Territorio* territorio) {
    //verificando se o ponteiro é válido
    if(territorio == nullptr) {
        std::cerr << "ERRO: Tentativa de remover territorio nulo!\n";
        return;
    }
    //procurando o território no array
    int n = -1;  //variável para guardar a posição do território no array (-1 pois não é uma posição válida no array)
    for(int i = 0; i < territoriosAtuais; i++) {
        if(territorios[i] == territorio) {  //se encontrar...
            n = i;  //grava a posição
            break;  //e para de procurar
        }
    }
    //se não encontrar o território (n ainda é -1)
    if(n == -1) {
        std::cerr << "ERRO: Territorio " << territorio->getNome() 
                << " nao encontrado no continente " << _nome << "\n";
        return;
    }
    //remove o território deslocando os elementos à direita para a esquerda
    for(int i = n; i < territoriosAtuais - 1; i++) {
        territorios[i] = territorios[i + 1];
    }
    // e marca a última posição como nullptr
    territorios[territoriosAtuais - 1] = nullptr;
    territoriosAtuais--;  //diminui o contador de territórios ocupados
}