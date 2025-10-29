/*
Nome: Murilo Sousa Ferreira
Matrícula: 113618
INF112 - Programação 2
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "jogo.h"

using namespace std;

void carregarMapa(const string& arquivo_territorios) {
    ifstream arquivo(arquivo_territorios);
    if (!arquivo.is_open()) {
        cout << "ERRO: Nao foi possivel abrir o arquivo: " << arquivo_territorios << "\n";
        return;
    }
    
    string linha;
    int tamanho_das_entradas[4];
    
    if (getline(arquivo, linha)) {
        stringstream ss(linha);
        string item;
        int tam = 0;
        while (getline(ss, item, ',')) {
            tamanho_das_entradas[tam] = stoi(item);
            tam++;
        }
    }
    
    vector<string> continentes(tamanho_das_entradas[0]);
    vector<string> territorios(tamanho_das_entradas[1]);
    vector<int> numero_de_territorios_por_continente(tamanho_das_entradas[0]);
    vector<string> objetivos(tamanho_das_entradas[3]);
    vector<vector<string>> fronteiras_por_territorio(tamanho_das_entradas[1]);
    
    int contador_territorios = 0;
    int contador_continente = 0;
    
    while (getline(arquivo, linha)) {
        if (linha.find(':') == string::npos && linha.find(',') != string::npos) {
            stringstream ss(linha);
            string continente, numero_de_territorios_str;
            getline(ss, continente, ',');
            getline(ss, numero_de_territorios_str);
            continentes[contador_continente] = continente;
            numero_de_territorios_por_continente[contador_continente] = stoi(numero_de_territorios_str);
            contador_continente++;
        }
        else if (linha.find(':') != string::npos) {
            stringstream ss(linha);
            string territorio, fronteiras, fronteira;
            getline(ss, territorio, ':');
            territorios[contador_territorios] = territorio;
            
            getline(ss, fronteiras);
            stringstream fs_filler(fronteiras);
            while (getline(fs_filler, fronteira, ',')) {
                fronteira.erase(0, fronteira.find_first_not_of(" \t\r\n"));
                fronteira.erase(fronteira.find_last_not_of(" \t\r\n") + 1);
                fronteiras_por_territorio[contador_territorios].push_back(fronteira);
            }
            contador_territorios++;
        }
    }
    
    int contador_objetivos = 0;
    while (getline(arquivo, linha)) {
        if (!linha.empty()) {
            objetivos[contador_objetivos] = linha;
            contador_objetivos++;
        }
    }
    arquivo.close();
    
    /** Testes de Leitura */
    for (int i = 0; i < tamanho_das_entradas[0]; i++) {
        cout << continentes[i] << " ";
    }
    cout << "\n------------------------------------------\n";
    
    for (int i = 0; i < tamanho_das_entradas[1]; i++) {
        cout << territorios[i] << ": ";
        for (size_t j = 0; j < fronteiras_por_territorio[i].size(); j++) {
            cout << fronteiras_por_territorio[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n------------------------------------------\n";
    
    for (int i = 0; i < tamanho_das_entradas[3]; i++) {
        cout << objetivos[i] << "\n";
    }
    cout << "\n";
}

int main() {
    // Inicializa gerador de números aleatórios
    srand(time(0));
    
    // Valores corretos conforme o arquivo
    int numero_territorios = 40;
    int numero_de_jogadores = 2;
    int numero_de_continentes = 6;
    int numero_de_objetivos = 6;
    
    cout << "=== CARREGANDO MAPA ===\n";
    carregarMapa("territorios (1).txt");
    
    cout << "\n=== INICIANDO JOGO WAR ===\n";
    Jogo war(numero_de_jogadores, numero_territorios, numero_de_continentes, numero_de_objetivos);
    
    war.organizarJogo();
    
    cout << "\n=== JOGO ORGANIZADO - INICIANDO PARTIDA ===\n";
    cout << "Pressione ENTER para comecar...\n";
    cin.get();
    
    int rodada = 0;

    while (war.fimDoJogo() == "nao") {
        rodada++;
        cout << "\n========== RODADA " << rodada << " ==========\n";
        war.iniciarJogada(war.getJogadorDaVez());
        
        // Mostra progresso a cada 50 rodadas
        if (rodada % 50 == 0) {
            cout << "\n--- PROGRESSO (Rodada " << rodada << ") ---\n";
            cout << "Pressione ENTER para continuar...\n";
            cin.ignore(1000, '\n');
        }
    }

    
    cout << "\n=== FIM DO JOGO ===\n";
    cout << "Total de rodadas: " << rodada << "\n";
    
    return 0;
}