#include "exercitoTerrestre.h"
#include "territorio.h"
#include "jogador.h"
#include <iostream>

//construtor
ExercitoTerrestre::ExercitoTerrestre(const std::string& nome, Jogador* dono) 
    : Exercito(nome, dono) {}
//destrutor
ExercitoTerrestre::~ExercitoTerrestre() {}

//ataque terrestre, que só pode atacar territórios que possuam fronteira com o território de origem
bool ExercitoTerrestre::ataque(Territorio* origem, Territorio* destino) {
    //verifica ponteiros válidos
    if(origem == nullptr || destino == nullptr) {
        std::cerr << "ERRO: Territorios invalidos para ataque!\n";
        return false;
    }
    if(origem->getExercitos() < 2 || destino->getExercitos() < 1){  //o jogador precisa ter >= tropas para atacar, assim como o defensor tem que ter pelo menos 1 tropa. Isso é válido em todos os ataques (terrestres/aéreos)
        std::cerr << "ERRO: voce precisa ter 2 tropas ou mais para atacar e territorio de destino precisa ter pelo menos 1 exercito 1!\n";
        return false;
    }
    //verifica as fronteiras, que é a diferença do ataque aéreo para o terrestre
    if(!origem->eFronteira(destino)) {
        std::cerr << "ERRO: Ataque terrestre so pode ocorrer entre territorios que possuam fronteira com o territorio de origem!\n";
        std::cerr << origem->getNome() << " nao faz fronteira com " << destino->getNome() << "\n";
        return false;
    }
    else {  //se ele puder atacar
        std::cout << "=== ATAQUE TERRESTRE ===\n";
        std::cout << "De: " << origem->getNome() << " (" << origem->getExercitos() << " exercitos)\n";
        std::cout << "Para: " << destino->getNome() << " (" << destino->getExercitos() << " exercitos)\n";
        int ataque, defesa;
        ataque = rolarDado();  //atribuindo valores aleatórios para o dado de quem ataca
        defesa = rolarDado();  //atribuindo valores aleatórios para o dado de quem defende
        if(defesa >= ataque){  //se o defensor ganha...
            origem->removerExercitos(1,origem);  //quem ataca perde 1 tropa
        }
        else {
            destino->removerExercitos(1,destino);  //se quem  ataca vence, então quem defende perde 1 tropa
        }
        if(destino->getExercitos() == 0){  //se o território defensor ficou sem tropas, o atacante conquista o território
            origem->removerExercitos(1, origem);
            destino->adicionarExercitos(1, destino);
            destino->setDono(origem->getDono());
            //atualiza posse dos jogadores
            if(origem->getDono() != nullptr) {
                origem->getDono()->adicionarTerritorio(destino, 1);
            }
        }
        return true;
    }
}