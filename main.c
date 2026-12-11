#include "floyd_warshall.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Grafo *grafo;
    int quantidade_vertices;
    int quantidade_arestas;
    int origem_consulta;
    int destino_consulta;
    int *caminho;
    int tamanho_caminho;

    scanf("%d %d", &quantidade_vertices, &quantidade_arestas);

    grafo = criar_grafo(quantidade_vertices);
    if (grafo == NULL) {
        printf("Nao foi possivel criar o grafo.\n");
        return 1;
    }

    for (int i = 0; i < quantidade_arestas; i++) {
        int origem;
        int destino;
        int peso;

        scanf("%d %d %d", &origem, &destino, &peso);
        adicionar_aresta(grafo, origem - 1, destino - 1, peso);
    }

    scanf("%d %d", &origem_consulta, &destino_consulta);

    executar_floyd_warshall(grafo);

    printf("Matriz das menores distancias:\n");
    printf("De/Para");
    for (int i = 0; i < quantidade_vertices; i++) {
        printf(" %d", i + 1);
    }
    printf("\n");

    for (int i = 0; i < quantidade_vertices; i++) {
        printf("%d", i + 1);
        for (int j = 0; j < quantidade_vertices; j++) {
            int distancia = obter_distancia(grafo, i, j);

            if (distancia == INT_MAX) {
                printf(" INF");
            } else {
                printf(" %d", distancia);
            }
        }
        printf("\n");
    }

    if (obter_distancia(grafo, origem_consulta - 1, destino_consulta - 1) == INT_MAX) {
        printf("Nao existe caminho de %d para %d.\n", origem_consulta, destino_consulta);
    } else {
        caminho = malloc(quantidade_vertices * sizeof(int));
        if (caminho == NULL) {
            printf("Nao foi possivel reservar memoria para o caminho.\n");
            liberar_grafo(grafo);
            return 1;
        }

        tamanho_caminho = reconstruir_caminho(grafo, origem_consulta - 1, destino_consulta - 1, caminho);

        printf("Menor caminho de %d ate %d: ", origem_consulta, destino_consulta);
        for (int i = 0; i < tamanho_caminho; i++) {
            printf("%d", caminho[i] + 1);
            if (i < tamanho_caminho - 1) {
                printf(" -> ");
            }
        }
        printf("\nCusto: %d\n", obter_distancia(grafo, origem_consulta - 1, destino_consulta - 1));
        free(caminho);
    }

    liberar_grafo(grafo);
    return 0;
}
