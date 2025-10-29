#include <iostream>
#include <cstdlib>
#include <string>
#include "jogo.h"
#include "territorio.h"
#include "continente.h"
#include "jogador.h"
#include "carta.h"
#include "exercito.h"
#include "exercitoAereo.h"
#include "exercitoTerrestre.h"

//construtor
Jogo::Jogo(int num_jogadores, int qtTerritorios, int qtContinentes, int qtObjetivos) {
    this->_num_jogadores = num_jogadores;
    this->_qtTerritorios = qtTerritorios;
    this->_qtContinentes = qtContinentes;
    this->_qtObjetivos = qtObjetivos;
    
    jogadores = new Jogador*[_num_jogadores];
    todosTerritorios = new Territorio*[_qtTerritorios];
    todosContinentes = new Continente*[_qtContinentes];
    todasCartas = new Carta*[_qtObjetivos];
    
    for (int i = 0; i < _num_jogadores; i++) jogadores[i] = nullptr;
    for (int i = 0; i < _qtTerritorios; i++) todosTerritorios[i] = nullptr;
    for (int i = 0; i < _qtContinentes; i++) todosContinentes[i] = nullptr;
    for (int i = 0; i < _qtObjetivos; i++) todasCartas[i] = nullptr;
    
    jogadorDaVez = nullptr;
}

//destrutor
Jogo::~Jogo() {
    //deletar os objetos criados com 'new'
    for (int i = 0; i < _num_jogadores; i++) {
        delete jogadores[i];
    }
    for (int i = 0; i < _qtTerritorios; i++) {
        delete todosTerritorios[i];
    }
    for (int i = 0; i < _qtContinentes; i++) {
        delete todosContinentes[i];
    }
    for (int i = 0; i < _qtObjetivos; i++) {
        delete todasCartas[i];
    }

    //deletar os arrays de ponteiros criados com 'new[]'
    delete[] jogadores;
    delete[] todosTerritorios;
    delete[] todosContinentes;
    delete[] todasCartas;
}

//gets
Jogador* Jogo::getJogadordavez() const {
    return jogadorDaVez;
}

Jogador* Jogo::getJogadorDaVez() const {
    return getJogadordavez();
}

//procura um território pelo nome e retorna ponteiro ou nullptr se não encontrado
Territorio* Jogo::buscarTerritorioPorNome(const std::string& nome) const {
    for (int i = 0; i < _qtTerritorios; i++) {
        if (todosTerritorios[i] != nullptr && todosTerritorios[i]->getNome() == nome) {
            return todosTerritorios[i];
        }
    }
    return nullptr;
}

//sets
void Jogo::setJogadordavez(Jogador* jogador) {
    jogadorDaVez = jogador;
}

//outros métodos

//organizar jogo
void Jogo::organizarJogo() {
    std::cout << "Criando cartas de objetivo...\n";
    std::string objetivosPadrao[] = {
        "Conquistar a America do Norte e Africa",
        "Conquistar a Asia e Africa",
        "Conquistar America do Norte e Oceania",
        "Conquistar 18 territorios",
        "Conquistar 24 territorios",
        "Conquistar 30 territorios"
    };
    
    for (int i = 0; i < _qtObjetivos && i < 6; i++) {
        todasCartas[i] = new Carta(objetivosPadrao[i]);
    }
    
    //criar jogadores com nome e objetivo
    std::cout << "Criando jogadores...\n";
    for (int i = 0; i < _num_jogadores; i++) {
        std::string nome = "Jogador " + std::to_string(i + 1);
        std::string objetivo = "";
        
        //pega um objetivo aleatório das cartas disponíveis
        if (todasCartas != nullptr && _qtObjetivos > 0) {
            int num_aleatorio = rand() % _qtObjetivos;
            if (todasCartas[num_aleatorio] != nullptr) {
                objetivo = todasCartas[num_aleatorio]->getObjetivo();
                std::cout << "  " << nome << " recebeu objetivo: " << objetivo << "\n";
            }
        }
        //cria o jogador já com nome e objetivo
        jogadores[i] = new Jogador(nome, objetivo);
    }
    
    //criando territórios
    std::cout << "Criando territorios...\n";
    for (int i = 0; i < _qtTerritorios; i++) {
        todosTerritorios[i] = new Territorio("Territorio_" + std::to_string(i + 1), 10); 
    }
    
    //distribuindo territórios em rodízio entre os jogadores
    std::cout << "Distribuindo territorios entre jogadores...\n";
    int indiceJogador = 0;
    for (int i = 0; i < _qtTerritorios; i++) {
        if (todosTerritorios[i] != nullptr) {
            todosTerritorios[i]->setDono(jogadores[indiceJogador]);
            todosTerritorios[i]->adicionarExercitos(1, todosTerritorios[i]);
            jogadores[indiceJogador]->adicionarTerritorio(todosTerritorios[i], 1);
            indiceJogador = (indiceJogador + 1) % _num_jogadores;
        }
    }
    
    //definindo o primeiro jogador
    jogadorDaVez = jogadores[0];

    //distribuição inicial
    std::cout << "\n=== DISTRIBUICAO INICIAL ===\n";
    for (int i = 0; i < _num_jogadores; i++) {
        std::cout << jogadores[i]->getNome() << ": " 
                  << jogadores[i]->getNumTerritorios() << " territorios\n";
        std::cout << "  Objetivo: " << jogadores[i]->getObjetivo() << "\n";
    }
    std::cout << "\n";
}

//iniciar jogada
void Jogo::iniciarJogada(Jogador* jogador) {
    std::cout << "\n=== Turno de " << jogador->getNome() << " ===\n";
    std::cout << "Territorios possuidos: " << jogador->getNumTerritorios() << "\n";
    std::cout << "Objetivo: " << jogador->getObjetivo() << "\n";
    
    //reforço
    int reforcos = jogador->getNumTerritorios() / 2;
    if (reforcos < 3) reforcos = 3;
    
    std::cout << "Reforcos recebidos: " << reforcos << "\n";
    
    //adiciona reforços no primeiro território do jogador
    for (int i = 0; i < _qtTerritorios; i++) {
        if (todosTerritorios[i] != nullptr && todosTerritorios[i]->getDono() == jogador) {
            distribuirExercitos(reforcos, todosTerritorios[i]);
            std::cout << "Reforcos adicionados em: " << todosTerritorios[i]->getNome() << "\n";
            break;
        }
    }
    
    //ataque
    bool atacou = false;
    for (int i = 0; i < _qtTerritorios && !atacou; i++) {
        Territorio* origem = todosTerritorios[i];
        
        if (origem == nullptr || origem->getDono() != jogador || origem->getExercitos() < 2) 
            continue;
        
        for (int j = 0; j < _qtTerritorios; j++) {
            Territorio* destino = todosTerritorios[j];
            
            if (destino == nullptr || destino->getDono() == jogador || destino->getExercitos() <= 0) 
                continue;
            
            //escolhe tipo de exército aleatoriamente
            Exercito* ex = nullptr;
            if (rand() % 2 == 0) {
                ex = new ExercitoTerrestre("Terrestre", jogador);
            } else {
                ex = new ExercitoAereo("Aereo", jogador);
            }
            
            bool resultado = ex->ataque(origem, destino);
            atacou = resultado;
            
            delete ex;
            
            if(atacou) break;
        }
    }
    
    if(!atacou) {
        std::cout << "Nenhum ataque realizado neste turno.\n";
    }
    
    //movimentação
    Territorio* origem = nullptr;
    Territorio* destino = nullptr;
    
    for (int i = 0; i < _qtTerritorios; i++) {
        if (todosTerritorios[i] != nullptr && 
            todosTerritorios[i]->getDono() == jogador && 
            todosTerritorios[i]->getExercitos() > 1) {
            origem = todosTerritorios[i];
            break;
        }
    }
    
    for (int j = 0; j < _qtTerritorios; j++) {
        if (todosTerritorios[j] != nullptr && 
            todosTerritorios[j]->getDono() == jogador && 
            todosTerritorios[j] != origem) {
            destino = todosTerritorios[j];
            break;
        }
    }
    
    if (origem && destino) {
        std::cout << "Movimentacao: 1 exercito de " << origem->getNome() 
                  << " para " << destino->getNome() << "\n";
        distribuirExercitos(1, origem, destino);
    }
    
    //verifica vitória
    if (fimDoJogo() != "nao") {
        return;
    }
    
    //passa a vez
    int indiceAtual = -1;
    for (int i = 0; i < _num_jogadores; i++) {
        if (jogadores[i] == jogador) {
            indiceAtual = i;
            break;
        }
    }
    int proximo = (indiceAtual + 1) % _num_jogadores;
    setJogadordavez(jogadores[proximo]);
}

// fim do jogo
std::string Jogo::fimDoJogo() const {
    for (int i = 0; i < _num_jogadores; i++) {
        Jogador* jogador = jogadores[i];
        if (jogador == nullptr)
            continue;
        
        //se o jogador dominou todos os territórios
        if (jogador->getNumTerritorios() >= _qtTerritorios) {
            std::cout << "\n*** VITORIA POR DOMINACAO TOTAL ***\n";
            std::cout << "O jogador " << jogador->getNome() << " venceu!\n";
            return jogador->getNome();
        }
        
        //se o jogador atingiu o objetivo da carta
        if (jogador->checarVitoria()) {
            std::cout << "\n*** VITORIA POR OBJETIVO ***\n";
            std::cout << "O jogador " << jogador->getNome() << " venceu!\n";
            std::cout << "Objetivo: " << jogador->getObjetivo() << "\n";
            return jogador->getNome();
        }
    }
    return "nao";
}

//quantidade de exércitos a ser deslocado de um território de origem para o de destino
void Jogo::distribuirExercitos(int qtExercitos, Territorio* origem, Territorio* destino) {
    if (origem == nullptr || destino == nullptr)
        return;
    if (origem->getExercitos() >= qtExercitos) {
        origem->removerExercitos(qtExercitos, origem);
        destino->adicionarExercitos(qtExercitos, destino);
    }
}

// Quantidade de exércitos a ser colocado em um território
void Jogo::distribuirExercitos(int qtExercitos, Territorio* destino) {
    if (destino == nullptr)
        return;
    destino->adicionarExercitos(qtExercitos, destino);
}

//distribui exércitos por nome de território
void Jogo::distribuirExercitos(int qtExercitos, const std::string& nomeDestino, Jogador* jogador) {
    Territorio* destino = buscarTerritorioPorNome(nomeDestino);
    if (destino == nullptr) return;
    if (jogador != nullptr && destino->getDono() != jogador) {
        return;
    }
    distribuirExercitos(qtExercitos, destino);
}

//distribui exércitos entre territórios identificados por nome
void Jogo::distribuirExercitos(int qtExercitos, const std::string& nomeOrigem, const std::string& nomeDestino) {
    Territorio* origem = buscarTerritorioPorNome(nomeOrigem);
    Territorio* destino = buscarTerritorioPorNome(nomeDestino);
    if (origem == nullptr || destino == nullptr) return;
    distribuirExercitos(qtExercitos, origem, destino);
}