#include "jogador.h"
#include <iostream>
#include "territorio.h"

//construtor
Jogador::Jogador(std::string nome, std::string objetivoInicial) {
    this->nome = nome;
    this->qtTerritorios = 0;
    this->capacidadeTerritorios = 10; //capacidade inicial
    this->territoriosPossuidos = new Territorio*[capacidadeTerritorios];
    //inicializa todos os ponteiros como nullptr
    for(int i = 0; i < capacidadeTerritorios; i++) {
        territoriosPossuidos[i] = nullptr;
    }
    this->objetivo = objetivoInicial;
}
//destrutor
Jogador::~Jogador() {
    delete[] territoriosPossuidos; //desaloca o array de ponteiros
}
//gets
std::string Jogador::getNome() const {
    return nome;
}
Territorio** Jogador::getTerritoriosPossuidos() const {
    return territoriosPossuidos;
}
int Jogador::getNumTerritorios() const {
    return qtTerritorios;
}
std::string Jogador::getObjetivo() const {
    return objetivo;
}
//adicionar território
bool Jogador::adicionarTerritorio(Territorio* territorio, int numExercitos) {
    //verifica se o ponteiro é válido
    if(territorio == nullptr) {
        std::cerr << "ERRO: Tentativa de adicionar territorio nulo!\n";
        return false;
    }
    //verifica se tem pelo menos 1 exército (regra do jogo)
    if(numExercitos < 1) {
        std::cerr << "ERRO: Um territorio deve ter pelo menos 1 exercito!\n";
        return false;
    }
    //se o array está cheio, expande
    if(qtTerritorios >= capacidadeTerritorios) {
        expandirTerritorios();
    }
    //adiciona o território
    territoriosPossuidos[qtTerritorios] = territorio;
    qtTerritorios++;  //incrementa 1 na quantidade de territórios que o jogador possui
    //adiciona os exércitos ao território
    territorio->adicionarExercitos(numExercitos, territorio);
    return true;
}
//remover território
bool Jogador::removerTerritorio(Territorio* territorio) {
    //verifica se o ponteiro é válido
    if(territorio == nullptr) {
        std::cerr << "ERRO: Tentativa de remover territorio nulo!\n";
        return false;
    }
    //procura o território no array
    int indiceEncontrado = -1;
    for(int i = 0; i < qtTerritorios; i++) {
        if(territoriosPossuidos[i] == territorio) {
            indiceEncontrado = i;
            break;
        }
    }
    //se não encontrou
    if(indiceEncontrado == -1) {
        std::cerr << "ERRO: Territorio " << territorio->getNome() 
                << " nao pertence ao jogador " << nome << "\n";
        return false;
    }
    //remove deslocando os elementos
    for(int i = indiceEncontrado; i < qtTerritorios - 1; i++) {
        territoriosPossuidos[i] = territoriosPossuidos[i + 1];
    }
    //marca a última posição como nullptr
    territoriosPossuidos[qtTerritorios - 1] = nullptr;
    qtTerritorios--;
    return true;
}
//checar vitória
bool Jogador::checarVitoria() const {
    if(objetivo.empty()) {
        return false;
    }
    std::string descricaoObjetivo = objetivo; 
    //verifica se conquistou o número de territórios necessário
    if(descricaoObjetivo.find("18 territorios") != std::string::npos) {
        return qtTerritorios >= 18;
    }
    if(descricaoObjetivo.find("24 territorios") != std::string::npos) {
        return qtTerritorios >= 24;
    }
    if(descricaoObjetivo.find("30 territorios") != std::string::npos) {
        return qtTerritorios >= 30;
    }
    if(descricaoObjetivo.find("America do Norte e Africa") != std::string::npos) {
        return false;
    }
    if(descricaoObjetivo.find("Asia e Africa") != std::string::npos) {
        return false;
    }
    if(descricaoObjetivo.find("America do Norte e Oceania") != std::string::npos) {
        return false;
    }
    return false;
}
//expandir territórios
void Jogador::expandirTerritorios() {
    //dobra a capacidade
    int novaCapacidade = capacidadeTerritorios * 2;
    Territorio** novoArray = new Territorio*[novaCapacidade];
    //copia os territórios existentes
    for(int i = 0; i < qtTerritorios; i++) {
        novoArray[i] = territoriosPossuidos[i];
    }
    //inicializa as novas posições como nullptr
    for(int i = qtTerritorios; i < novaCapacidade; i++) {
        novoArray[i] = nullptr;
    }
    //desaloca o array antigo
    delete[] territoriosPossuidos;
    //atualiza os ponteiros
    territoriosPossuidos = novoArray;
    capacidadeTerritorios = novaCapacidade;
}