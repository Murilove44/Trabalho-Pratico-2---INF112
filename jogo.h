#ifndef JOGO_H
#define JOGO_H

#include <string>
#include "territorio.h"
#include "continente.h"
#include "jogador.h"
#include "carta.h"

class Jogo {
    private:
        int _num_jogadores;  //número de jogadores
        int _qtTerritorios;  //quantidade de territórios
        int _qtContinentes;  //quantidade de continentes
        int _qtObjetivos;  //quantidade de objetivos
        //coleções dos ojetos do jogo
        Jogador** jogadores;
        Territorio** todosTerritorios;
        Continente** todosContinentes;
        Carta** todasCartas;
        //para os turnos
        Jogador* jogadorDaVez;
    public:
        //construtor
        Jogo(int num_jogadores, int qtTerritorios, int qtContinentes, int qtObjetivos);
        //destrutor
        ~Jogo();

        //métodos
        //para carregar os dados do arquivo e inicializar objetos
        void carregarDados(const std::string& arquivo_territorios);

        void organizarJogo();
        //gets
        Jogador* getJogadordavez() const;  //retorna o jogador que tem a vez
    // versão compatível com main.cpp (camelCase)
    Jogador* getJogadorDaVez() const;
    // procura um território pelo nome (útil para chamadas que usam nomes em main.cpp)
    Territorio* buscarTerritorioPorNome(const std::string& nome) const;
        //sets
        void setJogadordavez(Jogador* jogador);  //atualiza o jogador que tem a vez

        //outros métodos
        void iniciarJogada(Jogador* jogador);  //coordena a as ações relacionadas a vez do jogador

        std::string fimDoJogo() const;  //verifica a condição de vitória e retorna o nome do jogador vencedor, se houver
        
        //quantidade de exércitos a ser deslocado de um território de origem para o de destino:
        void distribuirExercitos(int qtExercitos, Territorio* territorioOrigem, Territorio* territorioDestino);

        //quantidade de exércitos a ser colocado em um território e o nome do território
        void distribuirExercitos(int qtExercitos, Territorio* destino);

        //usadas na main
        void distribuirExercitos(int qtExercitos, const std::string& nomeDestino, Jogador* jogador);
        void distribuirExercitos(int qtExercitos, const std::string& nomeOrigem, const std::string& nomeDestino);
};

#endif