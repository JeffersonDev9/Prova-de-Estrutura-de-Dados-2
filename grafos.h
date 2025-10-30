#ifndef GRAFOS_H
#define GRAFOS_H

class Graph {
private:
    int V;  // número de vértices
    int A;  // número de arestas
    int **adj;  // matriz de adjacência
    int **dist; // matriz de distâncias
    int *grau;  // grau dos vértices

    int** Aloca_MatrizInt(int l, int c);

public:
    Graph();
    ~Graph();
    int Ent_Grafo(const char Arq[30]);
    void Gera_Matriz_Adj(int l, int c); // REMOVIDO o parâmetro Md
    void NArestas(int l, int c);
    void Insere_Arco(int v, int w, int peso);
    void Remove_Arco(int v, int w);
    void Mostra_Grafo();
    void Imprime_Matriz(int n, int tipo);
    void GrauG(int n);
    void MostraGrauG(int n);
    int Menu_Grafo();
    void InicializarGrau(int n); // NOVO MÉTODO
};

#endif