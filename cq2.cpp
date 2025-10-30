#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>


#define inf 999999999
using namespace std;

// ========================== DECLARAÇaO DA CLASSE ==========================
class Graph {
private:
    int V;          // Número de vertices
    int A;          // Número de arestas
    int **adj;      // Matriz de adjacência
    int **dist;     // Matriz de distancias
    int *grau;      // Vetor de graus dos vertices
    int **pred;     // Matriz de predecessores para Floyd-Warshall

    // Metodo privado para alocaçao de matriz
    int **Aloca_MatrizInt(int l, int c) {
        int **M = (int**)malloc(l * sizeof(int*));
        for(int i = 0; i < l; i++) {
            M[i] = (int*)malloc(c * sizeof(int));
            for(int j = 0; j < c; j++)
                M[i][j] = 0;
        }
        return M;
    }

public:
    // Construtor e Destrutor
    Graph() {
        V = 0;
        A = 0;
        adj = nullptr;
        dist = nullptr;
        grau = nullptr;
        pred = nullptr;
    }

    ~Graph() {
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
        if(pred != nullptr) {
            for(int i = 0; i < V; i++) {
                free(pred[i]);
            }
            free(pred);
        }
    }

    // Metodos públicos
    int Ent_Grafo(const char Arq[30]);
    void Gera_Matriz_Adj(int l, int c);
    void NArestas(int l, int c);
    void Insere_Arco(int v, int w, int peso);
    void Remove_Arco(int v, int w);
    void Mostra_Grafo();
    void Imprime_Matriz(int n, int tipo);
    void GrauG(int n);
    void MostraGrauG(int n);
    void InicializarGrau(int n);
    int Menu_Grafo();
    
    // Novos metodos para Floyd-Warshall
    void FloydWarshall();
    void ReconstruirCaminho(int origem, int destino);
};

// ========================== FUNÇÕES DE INTERFACE =========================
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nPressione Enter para continuar...";
    cin.ignore();
    cin.get();
}

void showHeader(const char* title) {
    clearScreen();
    cout << "==========================================" << endl;
    cout << "          " << title << endl;
    cout << "==========================================" << endl;
}

// ========================== IMPLEMENTAÇÃO DOS MeTODOS ======================

int Graph::Ent_Grafo(const char Arq[30]) {
    FILE *arquivo = fopen(Arq, "r");
    if(!arquivo) {
        printf("Erro: O arquivo %s nao pode ser aberto\n", Arq);
        printf("Certifique-se de que o arquivo existe no diretorio.\n");
        pauseScreen();
        exit(1);
    }

    int nv;
    fscanf(arquivo, "%d", &nv);

    dist = Aloca_MatrizInt(nv, nv);
    
    // Ler as distancias do arquivo
    for(int i = 0; i < nv; i++) {
        for(int j = 0; j < nv; j++) {
            int valor;
            if(fscanf(arquivo, "%d", &valor) == 1) {
                if(i == j) {
                    dist[i][j] = 0;  // Distancia para si mesmo e sempre 0
                } else if(valor == 0) {
                    dist[i][j] = inf;  // 0 no arquivo significa sem conexao
                } else {
                    dist[i][j] = valor;  // Valor da distancia
                }
            }
        }
    }

    fclose(arquivo);
    V = nv;
    
    showHeader("GRAFO CARREGADO COM SUCESSO");
    cout << "Arquivo: " << Arq << endl;
    cout << "Numero de vertices: " << nv << endl;
    pauseScreen();
    
    return nv;
}

void Graph::Gera_Matriz_Adj(int l, int c) {
    adj = Aloca_MatrizInt(l, c);
    for(int i = 0; i < l; i++) {
        for(int j = 0; j < c; j++) {
            adj[i][j] = (dist[i][j] != 0 && dist[i][j] != inf) ? 1 : 0;
        }
    }
}

void Graph::NArestas(int l, int c) {
    int NA = 0;
    for(int i = 0; i < l; i++) {
        for(int j = i+1; j < c; j++) {
            if(adj[i][j] == 1) NA++;
        }
    }
    A = NA;
}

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

void Graph::Mostra_Grafo() {
    showHeader("VISUALIZACAO DO GRAFO");
    cout << "Grafo G(V,A)" << endl;
    cout << "Vertices: " << V << ", Arestas: " << A << endl;
    cout << "\nLista de Adjacencia:" << endl;
    
    for(int v = 0; v < V; v++) {
        cout << "Vertice " << v << " -> ";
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

void Graph::InicializarGrau(int n) {
    if(grau == nullptr) {
        grau = new int[n];
    }
    for(int i = 0; i < n; i++) {
        grau[i] = 0;
    }
}

void Graph::FloydWarshall() {
    showHeader("ALGORITMO DE FLOYD-WARSHALL");
    cout << "Calculando caminhos minimos entre todos os pares de vertices...\n" << endl;
    
    // Alocar matriz de predecessores se nao existir
    if(pred == nullptr) {
        pred = Aloca_MatrizInt(V, V);
        // Inicializar matriz de predecessores
        for(int i = 0; i < V; i++) {
            for(int j = 0; j < V; j++) {
                if(i != j && dist[i][j] != inf) {
                    pred[i][j] = i;
                } else {
                    pred[i][j] = -1;
                }
            }
        }
    }
    
    // Criar copia da matriz de distancias para nao modificar a original
    int **dist_copy = Aloca_MatrizInt(V, V);
    for(int i = 0; i < V; i++) {
        for(int j = 0; j < V; j++) {
            dist_copy[i][j] = dist[i][j];
        }
    }
    
    // Algoritmo de Floyd-Warshall
    for(int k = 0; k < V; k++) {
        cout << "Processando vertice intermediario: " << k << endl;
        
        for(int i = 0; i < V; i++) {
            for(int j = 0; j < V; j++) {
                if(dist_copy[i][k] != inf && dist_copy[k][j] != inf) {
                    if(dist_copy[i][j] > dist_copy[i][k] + dist_copy[k][j]) {
                        dist_copy[i][j] = dist_copy[i][k] + dist_copy[k][j];
                        pred[i][j] = pred[k][j];
                    }
                }
            }
        }
    }
    
    // Exibir matriz de distancias minimas
    cout << "\nMATRIZ DE DISTANCIAS MINIMAS (Floyd-Warshall):" << endl;
    cout << "    ";
    for(int i = 0; i < V; i++) cout << "[" << i << "] ";
    cout << endl;
    
    for(int i = 0; i < V; i++) {
        cout << "[" << i << "] ";
        for(int j = 0; j < V; j++) {
            if(dist_copy[i][j] == inf) cout << " inf ";
            else printf("%4d", dist_copy[i][j]);
        }
        cout << endl;
    }
    
    // Liberar memoria da copia
    for(int i = 0; i < V; i++) {
        free(dist_copy[i]);
    }
    free(dist_copy);
    
    pauseScreen();
}

void Graph::ReconstruirCaminho(int origem, int destino) {
    showHeader("RECONSTRUIR CAMINHO MINIMO");
    
    if(origem < 0 || origem >= V || destino < 0 || destino >= V) {
        cout << "Erro: Vertices invalidos!" << endl;
        cout << "Use valores entre 0 e " << V-1 << endl;
        pauseScreen();
        return;
    }
    
    if(pred == nullptr) {
        cout << "Erro: Execute primeiro o algoritmo de Floyd-Warshall!" << endl;
        pauseScreen();
        return;
    }
    
    cout << "Caminho minimo de " << origem << " para " << destino << ":" << endl;
    
    // Verificar se existe caminho
    if(pred[origem][destino] == -1) {
        cout << "Nao existe caminho entre " << origem << " e " << destino << "!" << endl;
        pauseScreen();
        return;
    }
    
    // Reconstruir caminho usando pilha
    int caminho[V];
    int index = 0;
    int atual = destino;
    
    while(atual != -1 && atual != origem) {
        caminho[index++] = atual;
        atual = pred[origem][atual];
    }
    
    if(atual == -1) {
        cout << "Nao existe caminho entre " << origem << " e " << destino << "!" << endl;
        pauseScreen();
        return;
    }
    
    // Exibir caminho
    cout << "Caminho: " << origem;
    for(int i = index - 1; i >= 0; i--) {
        cout << " -> " << caminho[i];
    }
    
    // Calcular distancia total
    int distancia_total = 0;
    atual = origem;
    for(int i = index - 1; i >= 0; i--) {
        int proximo = caminho[i];
        if(dist[atual][proximo] == inf) {
            cout << "\nErro: Distancia infinita encontrada no caminho!" << endl;
            pauseScreen();
            return;
        }
        distancia_total += dist[atual][proximo];
        atual = proximo;
    }
    
    cout << "\nDistancia total: " << distancia_total << endl;
    
    pauseScreen();
}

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
    cout << "7 - Floyd-Warshall (Caminhos Minimos)" << endl;
    cout << "8 - Reconstruir Caminho Especifico" << endl;
    cout << "9 - Sair" << endl;
    cout << "==========================================" << endl;
    cout << "Escolha uma opcao: ";
    
    int opc;
    cin >> opc;
    return opc;
}

// ========================== MAIN =============================================
int main() {
    setlocale(LC_ALL,"Portuguese");

    Graph *G1 = new Graph();
    
    showHeader("INICIALIZANDO SISTEMA");
    cout << "Carregando grafo do arquivo 'Dist5.txt'..." << endl;
    
    int n = G1->Ent_Grafo("c:\\Users\\Ruan\\Downloads\\Prova\\Dist5.txt");

    // Inicializaçao do grafo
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
                G1->Insere_Arco(inicio, fim, peso);
                break;
            case 5:
                showHeader("REMOVER ARCO");
                cout << "Digite os vertices (0 a " << n-1 << "):" << endl;
                cout << "Vertice inicio: "; 
                cin >> inicio;
                cout << "Vertice fim: "; 
                cin >> fim;
                G1->Remove_Arco(inicio, fim);
                break;
            case 6:
                G1->GrauG(n);
                G1->MostraGrauG(n);
                break;
            case 7:
                G1->FloydWarshall();
                break;
            case 8:
                showHeader("RECONSTRUIR CAMINHO MINIMO");
                cout << "Digite os vertices (0 a " << n-1 << "):" << endl;
                cout << "Vertice origem: "; 
                cin >> inicio;
                cout << "Vertice destino: "; 
                cin >> fim;
                G1->ReconstruirCaminho(inicio, fim);
                break;
            case 9:
                showHeader("SAINDO DO SISTEMA");
                cout << "Obrigado por usar o Sistema de Grafos!" << endl;
                break;
            default:
                showHeader("OPCAO INVALIDA");
                cout << "Por favor, escolha uma opcao entre 1 e 9." << endl;
                pauseScreen();
                break;
        }

    } while(OPC != 9);

    delete G1;
    return 0;
}