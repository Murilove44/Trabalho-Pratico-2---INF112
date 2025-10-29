#include "exercitoAereo.h"
#include "territorio.h"
#include "jogador.h"
#include <iostream>

//construtor
ExercitoAereo::ExercitoAereo(const std::string& nome, Jogador* dono) 
       : Exercito(nome, dono) {
}
//destrutor
ExercitoAereo::~ExercitoAereo() {}
//ataque aéreo, que pode atacar qualquer território
bool ExercitoAereo::ataque(Territorio* origem, Territorio* destino) {
    //verifica ponteiros válidos
    if(origem == nullptr || destino == nullptr) {
        std::cerr << "ERRO: Territorios invalidos para ataque!\n";
        return false;
    }
    if(origem->getExercitos() < 2 || destino->getExercitos() < 1){  //o jogador precisa ter >= tropas para atacar, assim como o defensor tem que ter pelo menos 1 tropa. Isso é válido em todos os ataques (terrestres/aéreos)
        std::cerr << "ERRO: voce precisa ter 2 tropas ou mais para atacar e territorio de destino precisa ter pelo menos 1 exercito 1!\n";
        return false;
    }
    else {  //se ele puder atacar
        std::cout << "=== ATAQUE AEREO ===\n";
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