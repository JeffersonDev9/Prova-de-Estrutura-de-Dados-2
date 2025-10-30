#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "grafos.h"
#include <locale.h>

#define inf 999999999
using namespace std;

// ========================== FUNCOES DE INTERFACE =========================
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nPressione Enter para continuar...";
    while(cin.get() != '\n');
}

void showHeader(const char* title) {
    clearScreen();
    cout << "==========================================" << endl;
    cout << "          " << title << endl;
    cout << "==========================================" << endl;
}

// ========================== CONSTRUTOR / DESTRUTOR ==========================
Graph::Graph() {
    V = 0;
    A = 0;
    adj = nullptr;
    dist = nullptr;
    grau = nullptr;
}

Graph::~Graph() {
    if(adj != nullptr) {
        for(int i = 0; i < V; i++) {
            free(adj[i]);
        }
        free(adj);
    }
    if(dist != nullptr) {
        for(int i = 0; i < V; i++) {
            free(dist[i]);
        }
        free(dist);
    }
    if(grau != nullptr) {
        delete[] grau;
    }
}

// ========================== ALOCACaO DE MATRIZ ==============================
int **Graph::Aloca_MatrizInt(int l, int c) {
    int **M = (int**)malloc(l * sizeof(int*));
    for(int i = 0; i < l; i++) {
        M[i] = (int*)malloc(c * sizeof(int));
        for(int j = 0; j < c; j++)
            M[i][j] = 0;
    }
    return M;
}

// ========================== LEITURA DO GRAFO =================================
int Graph::Ent_Grafo(const char Arq[30]) {
    FILE *arquivo = fopen(Arq, "r");
    if(!arquivo) {
        printf("Erro: O arquivo %s nao pode ser aberto\n", Arq);
        pauseScreen();
        exit(1);
    }

    int nv;
    fscanf(arquivo, "%d", &nv);

    dist = Aloca_MatrizInt(nv, nv);
    
    // Ler a matriz de distancias diretamente do arquivo
    for(int i = 0; i < nv; i++) {
        for(int j = 0; j < nv; j++) {
            int valor;
            if(fscanf(arquivo, "%d", &valor) == 1) {
                dist[i][j] = valor;
            } else {
                dist[i][j] = inf;
            }
        }
    }

    fclose(arquivo);
    V = nv;
    
    showHeader("GRAFO CARREGADO COM SUCESSO");
    cout << "Arquivo: " << Arq << endl;
    cout << "Numero de vertices: " << nv << endl;
    cout << "\nPressione Enter para continuar...";
    cin.get();
    
    return nv;
}

// ========================== MATRIZ DE ADJACeNCIA ============================
void Graph::Gera_Matriz_Adj(int l, int c) {
    adj = Aloca_MatrizInt(l, c);
    for(int i = 0; i < l; i++) {
        for(int j = 0; j < c; j++) {
            adj[i][j] = (dist[i][j] != 0 && dist[i][j] != inf) ? 1 : 0;
        }
    }
}

// ========================== CONTAGEM DE ARESTAS =============================
void Graph::NArestas(int l, int c) {
    int NA = 0;
    for(int i = 0; i < l; i++) {
        for(int j = i+1; j < c; j++) {
            if(adj[i][j] == 1) NA++;
        }
    }
    A = NA;
}

// ========================== INSERIR / REMOVER ARCO ===========================
void Graph::Insere_Arco(int v, int w, int peso) {
    showHeader("INSERIR ARCO");
    
    if(v < 0 || v >= V || w < 0 || w >= V) {
        cout << "Erro: Vertices invalidos!" << endl;
        cout << "Use valores entre 0 e " << V-1 << endl;
        pauseScreen();
        return;
    }
    
    if(v == w) {
        cout << "Erro: Nao e permitido laco (vertice igual a si mesmo)!" << endl;
        pauseScreen();
        return;
    }
    
    if(adj[v][w] == 0) {
        adj[v][w] = 1;
        adj[w][v] = 1;
        dist[v][w] = peso;
        dist[w][v] = peso;
        A++;
        cout << "Arco " << v << "-" << w << " inserido com peso " << peso << "!" << endl;
    } else {
        cout << "Arco " << v << "-" << w << " ja existe!" << endl;
    }
    pauseScreen();
}

void Graph::Remove_Arco(int v, int w) {
    showHeader("REMOVER ARCO");
    
    if(v < 0 || v >= V || w < 0 || w >= V) {
        cout << "Erro: Vertices invalidos!" << endl;
        cout << "Use valores entre 0 e " << V-1 << endl;
        pauseScreen();
        return;
    }
    
    if(adj[v][w] == 1) {
        adj[v][w] = 0;
        adj[w][v] = 0;
        dist[v][w] = inf;
        dist[w][v] = inf;
        A--;
        cout << "Arco " << v << "-" << w << " removido!" << endl;
    } else {
        cout << "Arco " << v << "-" << w << " nao existe!" << endl;
    }
    pauseScreen();
}

// ========================== MOSTRAR GRAFO ===================================
void Graph::Mostra_Grafo() {
    showHeader("VISUALIZACAO DO GRAFO");
    cout << "Grafo G(V,A)" << endl;
    cout << "Vertices: " << V << ", Arestas: " << A << endl;
    cout << "\nLista de Adjacencia:" << endl;
    
    for(int v = 0; v < V; v++) {
        cout << "Vertice " << v << " → ";
        bool temAresta = false;
        for(int w = 0; w < V; w++) {
            if(adj[v][w] == 1 && v != w) {
                cout << w << "(peso: " << dist[v][w] << ") ";
                temAresta = true;
            }
        }
        if(!temAresta) cout << "Nenhuma aresta";
        cout << endl;
    }
    pauseScreen();
}

// ========================== IMPRIMIR MATRIZES =================================
void Graph::Imprime_Matriz(int n, int tipo) {
    if(tipo == 1) {
        showHeader("MATRIZ DE DISTANCIAS");
        cout << "Legenda: 'inf' = sem conexao direta\n" << endl;
    } else {
        showHeader("MATRIZ DE ADJACENCIA");
        cout << "Legenda: 1 = existe aresta, 0 = nao existe aresta\n" << endl;
    }
    
    cout << "    ";
    for(int i = 0; i < n; i++) cout << "[" << i << "] ";
    cout << endl;
    
    for(int i = 0; i < n; i++) {
        cout << "[" << i << "] ";
        for(int j = 0; j < n; j++) {
            if(tipo == 1) {
                if(dist[i][j] == inf) cout << " inf ";
                else printf("%4d", dist[i][j]);
            } else {
                cout << "  " << adj[i][j] << "  ";
            }
        }
        cout << endl;
    }
    pauseScreen();
}

// ========================== GRAU DOS VERTICES =================================
void Graph::GrauG(int n) {
    if(grau == nullptr) {
        grau = new int[n];
    }
    for(int i = 0; i < n; i++) grau[i] = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(adj[i][j] == 1 && i != j) grau[i]++;
        }
    }
}

void Graph::MostraGrauG(int n) {
    showHeader("GRAU DOS VERTICES");
    cout << "Grau = numero de arestas incidentes no vertice\n" << endl;
    
    for(int i = 0; i < n; i++) {
        cout << "Vertice [" << i << "] = " << grau[i];
        if(grau[i] == 0) cout << " (vertice isolado)";
        else if(grau[i] == n-1) cout << " (vertice completo)";
        cout << endl;
    }
    pauseScreen();
}

// ========================== INICIALIZAR GRAU =================================
void Graph::InicializarGrau(int n) {
    if(grau == nullptr) {
        grau = new int[n];
    }
    for(int i = 0; i < n; i++) {
        grau[i] = 0;
    }
}

// ========================== MENU SIMPLES =====================================
int Graph::Menu_Grafo() {
    clearScreen();
    cout << "==========================================" << endl;
    cout << "       SISTEMA DE GERENCIAMENTO" << endl;
    cout << "             DE GRAFOS" << endl;
    cout << "==========================================" << endl;
    cout << "Vertices: " << V << " | Arestas: " << A << endl;
    cout << "==========================================" << endl;
    cout << "1 - Mostrar Grafo (Lista Adjacencia)" << endl;
    cout << "2 - Matriz de Adjacencia" << endl;
    cout << "3 - Matriz de Distancias" << endl;
    cout << "4 - Inserir Arco" << endl;
    cout << "5 - Remover Arco" << endl;
    cout << "6 - Grau dos Vertices" << endl;
    cout << "7 - Sair" << endl;
    cout << "==========================================" << endl;
    cout << "Escolha uma opcao: ";
    
    int opc;
    cin >> opc;
    cin.ignore(1000, '\n'); // Limpar buffer
    return opc;
}

// ========================== MAIN =============================================
int main() {
    setlocale(LC_ALL,"Portuguese");

    Graph *G1 = new Graph();
    
    showHeader("INICIALIZANDO SISTEMA");
    cout << "Carregando grafo do arquivo 'Dist5.txt'..." << endl;
    
    int n = G1->Ent_Grafo("c:\\Users\\Ruan\\Downloads\\Prova\\Dist5.txt");

    // Inicializacao do grafo
    G1->Gera_Matriz_Adj(n, n);
    G1->NArestas(n, n);
    G1->InicializarGrau(n);
    G1->GrauG(n);

    int OPC, inicio, fim, peso;

    do {
        OPC = G1->Menu_Grafo();

        switch(OPC) {
            case 1: 
                G1->Mostra_Grafo(); 
                break;
            case 2: 
                G1->Imprime_Matriz(n, 2); 
                break;
            case 3: 
                G1->Imprime_Matriz(n, 1); 
                break;
            case 4:
                showHeader("INSERIR NOVO ARCO");
                cout << "Digite os vertices (0 a " << n-1 << "):" << endl;
                cout << "Vertice inicio: "; 
                cin >> inicio;
                cout << "Vertice fim: "; 
                cin >> fim;
                cout << "Peso: "; 
                cin >> peso;
                cin.ignore(1000, '\n'); // Limpar buffer
                G1->Insere_Arco(inicio, fim, peso);
                break;
            case 5:
                showHeader("REMOVER ARCO");
                cout << "Digite os vertices (0 a " << n-1 << "):" << endl;
                cout << "Vertice inicio: "; 
                cin >> inicio;
                cout << "Vertice fim: "; 
                cin >> fim;
                cin.ignore(1000, '\n'); // Limpar buffer
                G1->Remove_Arco(inicio, fim);
                break;
            case 6:
                G1->GrauG(n);
                G1->MostraGrauG(n);
                break;
            case 7:
                showHeader("SAINDO DO SISTEMA");
                cout << "Obrigado por usar o Sistema de Grafos!" << endl;
                break;
            default:
                showHeader("OPCAO INVALIDA");
                cout << "Por favor, escolha uma opcao entre 1 e 7." << endl;
                pauseScreen();
                break;
        }

    } while(OPC != 7);

    delete G1;
    return 0;
}