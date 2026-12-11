# Floyd–Warshall

Aluno: Pedro Borras Souto  
Matrícula: 20250019554  
Algoritmo: Floyd–Warshall

O programa calcula as menores distancias entre todos os pares de vertices de um grafo direcionado mostra o caminho entre dois vertices escolhidos e seu custo.

## Arquivos

- `main.c`: le a entrada e mostra os resultados
- `floyd_warshall.h`: declara o tipo opaco e as operacoes do TAD
- `floyd_warshall.c`: guarda a estrutura do grafo e implementa as operacoes

## Compilar

Compile a implementacao do TAD para um arquivo objeto:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -c floyd_warshall.c -o floyd_warshall.o
```

Depois compile o programa principal e ligue ao arquivo objeto:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic main.c floyd_warshall.o -o floyd_warshall
```

## Executar

Salve os dados em entrada.txt e execute:

```sh
./floyd_warshall < entrada.txt
```

## Formato da entrada

Informe:

1. A quantidade de vertices N e de arestas M
2. Uma aresta por linha: origem destino peso
3. A origem e o destino da consulta

Os vertices sao numerados de 1 ate N. O grafo e direcionado. Para representar uma ligacao nos dois sentidos, informe uma aresta em cada direcao. Se houver mais de uma aresta entre o mesmo par, o programa usa a de menor peso

Informe pelo menos 1 vertice e use pesos inteiros positivos (maiores que zero). O programa assume que a entrada segue esse formato. INF significa que nao existe caminho entre aquele par.

## Exemplo

Entrada:

```text
4 5
1 2 5
1 4 10
2 3 3
2 4 8
3 4 1
1 4
```

Saida esperada:

```text
Matriz das menores distancias:
De/Para 1 2 3 4
1 0 5 8 9
2 INF 0 3 4
3 INF INF 0 1
4 INF INF INF 0
Menor caminho de 1 ate 4: 1 -> 2 -> 3 -> 4
Custo: 9
```

## Complexidade

- Tempo: O(N³)
- Espaco: O(N²)

## Video

Link do video: https://youtu.be/ijiedYjG2I8
