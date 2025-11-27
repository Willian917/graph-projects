#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/graph.h"

/*
 Disciplinas como grafo direcionado (prérequisitos: A -> B significa A é pré para B)
 Comandos:
  add <id>
  prereq <a> <b>   (a é pré para b => aresta a -> b)
  prereqs <id>     (listar pré-requisitos diretos)
  hasdep <a> <b>   (verificar se a é dependência de b)
  exit
*/

static void prompt() { printf("disc> "); }

int main() {
    Graph *g = graph_create(true);
    graph_add_vertex(g, "CALC1");
    graph_add_vertex(g, "PROG");
    graph_add_vertex(g, "DATA");
    graph_add_edge(g, "CALC1", "DATA", 1.0, 0.0); // CALC1 -> DATA
    graph_add_edge(g, "PROG", "DATA", 1.0, 0.0);  // PROG -> DATA

    char line[128];
    printf("Demo disciplinas: CALC1, PROG, DATA (CALC1->DATA, PROG->DATA)\n");
    while (1) {
        prompt();
        if (!fgets(line, sizeof(line), stdin)) break;
        if (strncmp(line, "exit", 4) == 0) break;
        char op[16];
        if (sscanf(line, "%15s", op) != 1) continue;
        if (strcmp(op, "add") == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                if (graph_add_vertex(g, id) >= 0) printf("Disciplina %s adicionada\n", id);
                else printf("Erro (talvez já exista)\n");
            }
        } else if (strcmp(op, "prereq") == 0) {
            char a[64], b[64];
            if (sscanf(line, "%*s %63s %63s", a, b) == 2) {
                if (graph_add_edge(g, a, b, 1.0, 0.0) == 0) printf("Pré-requisito %s -> %s adicionado\n", a, b);
                else printf("Erro adicionando pré-requisito (verifique disciplinas)\n");
            }
        } else if (strcmp(op, "prereqs") == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                int cnt=0;
                char **arr = graph_neighbors(g, id, &cnt);
                if (!arr) printf("Nenhum pré-requisito direto (ou disciplina não existe)\n");
                else {
                    printf("Pré-requisitos diretos de %s:\n", id);
                    for (int i=0;i<cnt;i++) { printf(" - %s\n", arr[i]); free(arr[i]); }
                    free(arr);
                }
            }
        } else if (strcmp(op, "hasdep") == 0) {
            char a[64], b[64];
            if (sscanf(line, "%*s %63s %63s", a, b) == 2) {
                printf("%s\n", graph_has_path(g, a, b) ? "Existe dependência" : "Não existe dependência");
            }
        } else {
            printf("Comandos: add <id>, prereq <a> <b>, prereqs <id>, hasdep <a> <b>, exit\n");
        }
    }

    graph_free(g);
    return 0;
}
