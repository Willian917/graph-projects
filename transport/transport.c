#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/graph.h"

/*
 Simples demo de transporte público (estações como vértices).
 Comandos:
  addv <id>
  addc <from> <to> <time>
  route <src> <dst>
  has <src> <dst>
  exit
*/

static void prompt() { printf("transport> "); }

int main() {
    Graph *g = graph_create(false); // não-direcionado (conexões bidirecionais)
    printf("Demo transporte: estações de exemplo: A, B, C, D\n");
    graph_add_vertex(g, "A");
    graph_add_vertex(g, "B");
    graph_add_vertex(g, "C");
    graph_add_vertex(g, "D");
    graph_add_edge(g, "A", "B", 10.0, 0.0);
    graph_add_edge(g, "B", "C", 12.0, 0.0);
    graph_add_edge(g, "A", "D", 30.0, 0.0);
    graph_add_edge(g, "C", "D", 8.0, 0.0);

    char line[128];
    while (1) {
        prompt();
        if (!fgets(line, sizeof(line), stdin)) break;
        if (strncmp(line, "exit", 4) == 0) break;
        if (strncmp(line, "addv", 4) == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                if (graph_add_vertex(g, id) >= 0) printf("Estação %s adicionada\n", id);
                else printf("Erro (talvez já exista)\n");
            }
        } else if (strncmp(line, "addc", 4) == 0) {
            char a[64], b[64]; double t;
            if (sscanf(line, "%*s %63s %63s %lf", a, b, &t) == 3) {
                if (graph_add_edge(g, a, b, t, 0.0) == 0) printf("Conexão %s-%s (%.1f) adicionada\n", a, b, t);
                else printf("Erro adicionando conexão\n");
            }
        } else if (strncmp(line, "route", 5) == 0) {
            char s[64], d[64];
            if (sscanf(line, "%*s %63s %63s", s, d) == 2) {
                char **path = NULL; int len=0; double dist=0;
                int r = graph_dijkstra(g, s, d, &path, &len, &dist);
                if (r==0) {
                    printf("Melhor trajeto (%.1f): ", dist);
                    for (int i=0;i<len;i++) {
                        printf("%s", path[i]);
                        if (i<len-1) printf(" -> ");
                        free(path[i]);
                    }
                    printf("\n");
                    free(path);
                } else printf("Sem trajeto\n");
            }
        } else if (strncmp(line, "has", 3) == 0) {
            char s[64], d[64];
            if (sscanf(line, "%*s %63s %63s", s, d) == 2) {
                printf("%s\n", graph_has_path(g, s, d) ? "sim" : "não");
            }
        } else {
            printf("Comandos: addv <id>, addc <from> <to> <time>, route <src> <dst>, has <src> <dst>, exit\n");
        }
    }

    graph_free(g);
    return 0;
}
