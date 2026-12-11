#include "floyd_warshall.h"
#include <limits.h>
#include <stdlib.h>

struct Grafo {
    int quantidade_vertices;
    int **distancia;
    int **proximo;
};

Grafo *criar_grafo(int quantidade_vertices)
{
    Grafo *grafo = malloc(sizeof(Grafo));

    if (quantidade_vertices < 1 || grafo == NULL) {
        free(grafo);
        return NULL;
    }

    grafo->quantidade_vertices = quantidade_vertices;
    grafo->distancia = calloc(quantidade_vertices, sizeof(int *));
    grafo->proximo = calloc(quantidade_vertices, sizeof(int *));

    if (grafo->distancia == NULL || grafo->proximo == NULL) {
        liberar_grafo(grafo);
        return NULL;
    }

    for (int i = 0; i < quantidade_vertices; i++) {
        grafo->distancia[i] = calloc(quantidade_vertices, sizeof(int));
        grafo->proximo[i] = calloc(quantidade_vertices, sizeof(int));

        if (grafo->distancia[i] == NULL || grafo->proximo[i] == NULL) {
            liberar_grafo(grafo);
            return NULL;
        }

        for (int j = 0; j < quantidade_vertices; j++) {
            if (i == j) {
                grafo->distancia[i][j] = 0;
                grafo->proximo[i][j] = i;
            } else {
                grafo->distancia[i][j] = INT_MAX;
                grafo->proximo[i][j] = -1;
            }
        }
    }

    return grafo;
}

void liberar_grafo(Grafo *grafo)
{
    if (grafo == NULL) {
        return;
    }

    if (grafo->distancia != NULL) {
        for (int i = 0; i < grafo->quantidade_vertices; i++) {
            free(grafo->distancia[i]);
        }
    }
    if (grafo->proximo != NULL) {
        for (int i = 0; i < grafo->quantidade_vertices; i++) {
            free(grafo->proximo[i]);
        }
    }

    free(grafo->distancia);
    free(grafo->proximo);
    free(grafo);
}

void adicionar_aresta(Grafo *grafo, int origem, int destino, int peso)
{
    if (peso < grafo->distancia[origem][destino]) {
        grafo->distancia[origem][destino] = peso;
        grafo->proximo[origem][destino] = destino;
    }
}

void executar_floyd_warshall(Grafo *grafo)
{
    for (int k = 0; k < grafo->quantidade_vertices; k++) {
        for (int i = 0; i < grafo->quantidade_vertices; i++) {
            for (int j = 0; j < grafo->quantidade_vertices; j++) {
                if (grafo->distancia[i][k] != INT_MAX && grafo->distancia[k][j] != INT_MAX) {
                    int novo_custo = grafo->distancia[i][k] + grafo->distancia[k][j];

                    if (novo_custo < grafo->distancia[i][j]) {
                        grafo->distancia[i][j] = novo_custo;
                        grafo->proximo[i][j] = grafo->proximo[i][k];
                    }
                }
            }
        }
    }
}

int obter_distancia(Grafo *grafo, int origem, int destino)
{
    return grafo->distancia[origem][destino];
}

int reconstruir_caminho(Grafo *grafo, int origem, int destino, int caminho[])
{
    int atual = origem;
    int tamanho = 0;

    caminho[tamanho] = atual;
    tamanho++;

    while (atual != destino) {
        atual = grafo->proximo[atual][destino];
        caminho[tamanho] = atual;
        tamanho++;
    }

    return tamanho;
}
