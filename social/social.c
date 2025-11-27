#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/graph.h"

/*
 Rede social simples (grafo não direcionado)
 Comandos:
  addu <id>
  fri <a> <b>   (criar amizade)
  friends <id>  (listar)
  suggest <id>  (amigos de amigos)
  exit
*/

static void prompt() { printf("social> "); }

int main() {
    Graph *g = graph_create(false);
    graph_add_vertex(g, "alice");
    graph_add_vertex(g, "bob");
    graph_add_vertex(g, "carol");
    graph_add_vertex(g, "dave");
    graph_add_edge(g, "alice", "bob", 1.0, 0.0);
    graph_add_edge(g, "bob", "carol", 1.0, 0.0);
    graph_add_edge(g, "carol", "dave", 1.0, 0.0);

    char line[128];
    while (1) {
        prompt();
        if (!fgets(line, sizeof(line), stdin)) break;
        if (strncmp(line, "exit", 4) == 0) break;
        if (strncmp(line, "adu", 3) == 0 || strncmp(line, " addu", 5) == 0) {} /* prevenir confusão */
        if (strncmp(line, "addu", 4) == 0 || strncmp(line, "allu", 4) == 0 || strncmp(line,"addu",4)==0) {}
        char op[16];
        if (sscanf(line, "%15s", op) != 1) continue;
        if (strcmp(op, "addu") == 0 || strcmp(op, "addu") == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                if (graph_add_vertex(g, id) >= 0) printf("Usuário %s adicionado.\n", id);
                else printf("Erro (já existe?).\n");
            }
        } else if (strcmp(op, "fri") == 0) {
            char a[64], b[64];
            if (sscanf(line, "%*s %63s %63s", a, b) == 2) {
                if (graph_add_edge(g, a, b, 1.0, 0.0) == 0) printf("%s e %s agora são amigos.\n", a, b);
                else printf("Erro criando amizade.\n");
            }
        } else if (strcmp(op, "friends") == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                int c=0; char **arr = graph_neighbors(g, id, &c);
                if (!arr) printf("Nenhum amigo ou usuário não existe.\n");
                else {
                    printf("Amigos de %s:\n", id);
                    for (int i=0;i<c;i++) { printf(" - %s\n", arr[i]); free(arr[i]); }
                    free(arr);
                }
            }
        } else if (strcmp(op, "suggest") == 0) {
            char id[64];
            if (sscanf(line, "%*s %63s", id) == 1) {
                int c=0;
                char **friends = graph_neighbors(g, id, &c);
                if (!friends) { printf("Nenhum amigo ou usuário não existe.\n"); continue; }
                /* friends-of-friends: coletar contagens */
                // simples: itera sobre cada amigo, pega seus amigos e conta
                typedef struct pair { char *name; int count; } pair;
                pair *list = NULL; int lcap=0, lsz=0;
                for (int i=0;i<c;i++) {
                    int c2=0;
                    char **fof = graph_neighbors(g, friends[i], &c2);
                    if (!fof) continue;
                    for (int j=0;j<c2;j++) {
                        if (strcmp(fof[j], id)==0) { free(fof[j]); continue; } // pular o próprio
                        // pular se já é amigo
                        bool isfriend=false;
                        for (int x=0;x<c;x++) if (strcmp(friends[x], fof[j])==0) { isfriend=true; break; }
                        if (isfriend) { free(fof[j]); continue; }
                        // procurar em list
                        int found=-1;
                        for (int k=0;k<lsz;k++) if (strcmp(list[k].name, fof[j])==0) { found=k; break; }
                        if (found==-1) {
                            if (lsz==lcap) { lcap = lcap? lcap*2:4; list = realloc(list, sizeof(pair)*lcap); }
                            list[lsz].name = strdup(fof[j]);
                            list[lsz].count = 1;
                            lsz++;
                        } else list[found].count++;
                        free(fof[j]);
                    }
                    free(fof);
                }
                if (lsz==0) printf("Nenhuma sugestão encontrada.\n");
                else {
                    printf("Sugestões de amizade para %s:\n", id);
                    for (int i=0;i<lsz;i++) printf(" - %s (mutuos: %d)\n", list[i].name, list[i].count);
                    for (int i=0;i<lsz;i++) free(list[i].name);
                    free(list);
                }
                for (int i=0;i<c;i++) free(friends[i]);
                free(friends);
            }
        } else {
            printf("Comandos: addu <id>, fri <a> <b>, friends <id>, suggest <id>, exit\n");
        }
    }

    graph_free(g);
    return 0;
}
