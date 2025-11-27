#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

/*
 Simple graph library (versão enxuta)
 - vértices identificados por strings (id)
 - lista de adjacência com pesos (double)
 - grafos podem ser direcionados (directed = true) ou não
*/

typedef struct Edge {
    int to;                 // índice do vértice destino
    double weight;          // peso (tempo/distância/custo)
    double cost;            // custo opcional (pode ser 0)
    struct Edge *next;
} Edge;

typedef struct Vertex {
    char *id;               // string id
    Edge *edges;            // lista de adjacência
} Vertex;

typedef struct Graph {
    Vertex **verts;         // array de ponteiros para vértices
    int nverts;             // quantidade atual
    int capacity;           // espaço alocado
    bool directed;
} Graph;

/* criação / destruição */
Graph *graph_create(bool directed);
void graph_free(Graph *g);

/* vértices */
int graph_add_vertex(Graph *g, const char *id); // retorna índice do vértice (>=0) ou -1 erro
int graph_remove_vertex(Graph *g, const char *id); // remove vértice e arestas associadas

/* arestas */
int graph_add_edge(Graph *g, const char *from, const char *to, double weight, double cost); // retorna 0 ok, -1 erro
int graph_remove_edge(Graph *g, const char *from, const char *to); // retorna 0 ok, -1 erro

/* consultas */
char **graph_neighbors(Graph *g, const char *id, int *out_count); // retorna array de ids (malloc) — liberar com free()
bool graph_has_path(Graph *g, const char *src, const char *dst); // BFS

/* algoritmos */
int graph_dijkstra(Graph *g, const char *src, const char *dst, char ***out_path, int *out_len, double *out_dist); // retorna 0 se achou, 1 se não existe, -1 erro

/* utilitários */
int graph_index_of(Graph *g, const char *id); // retorna índice ou -1

#endif // GRAPH_H
