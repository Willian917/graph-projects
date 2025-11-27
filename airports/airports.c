#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/graph.h"

/*
 Simple demo program for airport routes.
 Commands:
  addv <id>
  adde <from> <to> <time>
  list <id>
  path <src> <dst>
  haspath <src> <dst>
  rmv <id>
  rme <from> <to>
  exit
*/

static void prompt() {
    printf("airports> ");
}

int main() {
    Graph *g = graph_create(true); // directed
    char cmd[64];

    /* inserção de exemplo */
    graph_add_vertex(g, "GRU"); // São Paulo Guarulhos
    graph_add_vertex(g, "CGH"); // Congonhas
    graph_add_vertex(g, "GIG"); // Rio Galeão
    graph_add_vertex(g, "SDU"); // Santos Dumont

    graph_add_edge(g, "GRU", "GIG", 60.0, 100.0);
    graph_add_edge(g, "GRU", "CGH", 30.0, 50.0);
    graph_add_edge(g, "CGH", "SDU", 80.0, 120.0);
    graph_add_edge(g, "GIG", "SDU", 25.0, 60.0);

    printf("Demo: aeroportos carregados (GRU, CGH, GIG, SDU) e algumas rotas.\n");
    printf("Digite 'help' para comandos.\n");

    while (1) {
        prompt();
        if (!fgets(cmd, sizeof(cmd), stdin)) break;
        if (strncmp(cmd, "exit", 4) == 0) break;
        if (strncmp(cmd, "help", 4) == 0) {
            printf("Commands: addv <id>, adde <from> <to> <time>, list <id>, path <src> <dst>, haspath <src> <dst>, rmv <id>, rme <from> <to>, exit\n");
            continue;
        }
        char op[16];
        if (sscanf(cmd, "%15s", op) != 1) continue;
        if (strcmp(op, "addv") == 0) {
            char id[64];
            if (sscanf(cmd, "%*s %63s", id) == 1) {
                if (graph_add_vertex(g, id) >= 0) printf("Vértice %s adicionado.\n", id);
                else printf("Erro adicionando %s (já existe?).\n", id);
            }
        } else if (strcmp(op, "adde") == 0) {
            char a[64], b[64]; double t;
            if (sscanf(cmd, "%*s %63s %63s %lf", a, b, &t) == 3) {
                if (graph_add_edge(g, a, b, t, 0.0) == 0) printf("Aresta %s -> %s (%.1f) adicionada.\n", a, b, t);
                else printf("Erro adicionando aresta (verifique ids).\n");
            }
        } else if (strcmp(op, "list") == 0) {
            char id[64];
            if (sscanf(cmd, "%*s %63s", id) == 1) {
                int c=0;
                char **neigh = graph_neighbors(g, id, &c);
                if (!neigh) { printf("Nenhum voo saindo de %s ou aeroporto não existe.\n", id); }
                else {
                    printf("Voos a partir de %s:\n", id);
                    for (int i=0;i<c;i++) { printf(" - %s\n", neigh[i]); free(neigh[i]); }
                    free(neigh);
                }
            }
        } else if (strcmp(op, "haspath") == 0) {
            char s[64], t[64];
            if (sscanf(cmd, "%*s %63s %63s", s, t) == 2) {
                printf("%s\n", graph_has_path(g, s, t) ? "Existe rota" : "Não existe rota");
            }
        } else if (strcmp(op, "path") == 0) {
            char s[64], t[64];
            if (sscanf(cmd, "%*s %63s %63s", s, t) == 2) {
                char **path = NULL; int len = 0; double dist = 0;
                int r = graph_dijkstra(g, s, t, &path, &len, &dist);
                if (r == 0) {
                    printf("Caminho mais rápido (%.1f): ", dist);
                    for (int i=0;i<len;i++) {
                        printf("%s", path[i]);
                        if (i < len-1) printf(" -> ");
                        free(path[i]);
                    }
                    printf("\n");
                    free(path);
                } else if (r == 1) {
                    printf("Não existe caminho entre %s e %s\n", s, t);
                } else printf("Erro.\n");
            }
        } else if (strcmp(op, "rmv") == 0) {
            char id[64];
            if (sscanf(cmd, "%*s %63s", id) == 1) {
                if (graph_remove_vertex(g, id) == 0) printf("%s removido.\n", id);
                else printf("Erro removendo %s.\n", id);
            }
        } else if (strcmp(op, "rme") == 0) {
            char a[64], b[64];
            if (sscanf(cmd, "%*s %63s %63s", a, b) == 2) {
                if (graph_remove_edge(g, a, b) == 0) printf("Aresta %s -> %s removida.\n", a, b);
                else printf("Erro removendo aresta.\n");
            }
        } else {
            printf("Comando desconhecido. Digite 'help'.\n");
        }
    }

    graph_free(g);
    printf("Saindo.\n");
    return 0;
}
