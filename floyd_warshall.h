#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

typedef struct Grafo Grafo;

Grafo *criar_grafo(int quantidade_vertices);
void liberar_grafo(Grafo *grafo);
void adicionar_aresta(Grafo *grafo, int origem, int destino, int peso);
void executar_floyd_warshall(Grafo *grafo);
int obter_distancia(Grafo *grafo, int origem, int destino);
int reconstruir_caminho(Grafo *grafo, int origem, int destino, int caminho[]);

#endif
