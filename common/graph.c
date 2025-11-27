#include "graph.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include <float.h>

#define INITIAL_CAPACITY 8
#define MIN(a,b) ((a)<(b)?(a):(b))

/* Helpers */
static char *strdup_safe(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *c = malloc(n);
    if (c) memcpy(c, s, n);
    return c;
}

Graph *graph_create(bool directed) {
    Graph *g = malloc(sizeof(Graph));
    if (!g) return NULL;
    g->nverts = 0;
    g->capacity = INITIAL_CAPACITY;
    g->verts = calloc(g->capacity, sizeof(Vertex*));
    g->directed = directed;
    return g;
}

void graph_free(Graph *g) {
    if (!g) return;
    for (int i=0;i<g->nverts;i++) {
        Vertex *v = g->verts[i];
        if (!v) continue;
        free(v->id);
        Edge *e = v->edges;
        while (e) {
            Edge *nx = e->next;
            free(e);
            e = nx;
        }
        free(v);
    }
    free(g->verts);
    free(g);
}

int graph_index_of(Graph *g, const char *id) {
    if (!g || !id) return -1;
    for (int i=0;i<g->nverts;i++) {
        if (g->verts[i] && strcmp(g->verts[i]->id, id) == 0) return i;
    }
    return -1;
}

static int ensure_capacity(Graph *g) {
    if (g->nverts < g->capacity) return 0;
    int newcap = g->capacity * 2;
    Vertex **newv = realloc(g->verts, newcap * sizeof(Vertex*));
    if (!newv) return -1;
    g->verts = newv;
    for (int i=g->capacity;i<newcap;i++) g->verts[i] = NULL;
    g->capacity = newcap;
    return 0;
}

int graph_add_vertex(Graph *g, const char *id) {
    if (!g || !id) return -1;
    if (graph_index_of(g, id) != -1) return -1; // já existe
    if (ensure_capacity(g) != 0) return -1;
    Vertex *v = malloc(sizeof(Vertex));
    if (!v) return -1;
    v->id = strdup_safe(id);
    v->edges = NULL;
    g->verts[g->nverts] = v;
    g->nverts++;
    return g->nverts - 1;
}

/* remove todas as arestas que apontam para index 'idx' */
static void remove_incoming_edges(Graph *g, int idx) {
    for (int i=0;i<g->nverts;i++) {
        Vertex *v = g->verts[i];
        if (!v) continue;
        Edge **prev = &v->edges;
        Edge *cur = v->edges;
        while (cur) {
            if (cur->to == idx) {
                Edge *tmp = cur;
                *prev = cur->next;
                cur = cur->next;
                free(tmp);
            } else {
                /* se a aresta aponta para índice maior que idx, devemos decrementar (pois vamos compactar a lista de vertices) */
                if (cur->to > idx) cur->to -= 1;
                prev = &cur->next;
                cur = cur->next;
            }
        }
    }
}

int graph_remove_vertex(Graph *g, const char *id) {
    if (!g || !id) return -1;
    int idx = graph_index_of(g, id);
    if (idx == -1) return -1;
    /* remove o vértice idx */
    Vertex *v = g->verts[idx];
    free(v->id);
    Edge *e = v->edges;
    while (e) { Edge *nx = e->next; free(e); e = nx; }
    free(v);

    /* shift left o array de vértices */
    for (int i=idx;i<g->nverts-1;i++) {
        g->verts[i] = g->verts[i+1];
    }
    g->verts[g->nverts-1] = NULL;
    g->nverts--;

    /* remover arestas que apontem para idx e corrigir índices maiores */
    remove_incoming_edges(g, idx);
    return 0;
}

int graph_add_edge(Graph *g, const char *from, const char *to, double weight, double cost) {
    if (!g || !from || !to) return -1;
    int i = graph_index_of(g, from);
    int j = graph_index_of(g, to);
    if (i == -1 || j == -1) return -1;
    /* evitar duplicatas simples: se já existir aresta com mesmo destino, atualizar peso */
    Edge *cur = g->verts[i]->edges;
    while (cur) {
        if (cur->to == j) {
            cur->weight = weight;
            cur->cost = cost;
            return 0;
        }
        cur = cur->next;
    }
    Edge *e = malloc(sizeof(Edge));
    if (!e) return -1;
    e->to = j;
    e->weight = weight;
    e->cost = cost;
    e->next = g->verts[i]->edges;
    g->verts[i]->edges = e;

    if (!g->directed) {
        /* adicionar aresta reversa com mesmo peso/custo */
        Edge *e2 = malloc(sizeof(Edge));
        if (!e2) return -1;
        e2->to = i;
        e2->weight = weight;
        e2->cost = cost;
        e2->next = g->verts[j]->edges;
        g->verts[j]->edges = e2;
    }
    return 0;
}

int graph_remove_edge(Graph *g, const char *from, const char *to) {
    if (!g || !from || !to) return -1;
    int i = graph_index_of(g, from);
    int j = graph_index_of(g, to);
    if (i == -1 || j == -1) return -1;
    Edge **prev = &g->verts[i]->edges;
    Edge *cur = g->verts[i]->edges;
    bool found = false;
    while (cur) {
        if (cur->to == j) {
            Edge *tmp = cur;
            *prev = cur->next;
            cur = cur->next;
            free(tmp);
            found = true;
            break;
        } else {
            prev = &cur->next;
            cur = cur->next;
        }
    }
    if (!g->directed) {
        /* remover inversa */
        prev = &g->verts[j]->edges;
        cur = g->verts[j]->edges;
        while (cur) {
            if (cur->to == i) {
                Edge *tmp = cur;
                *prev = cur->next;
                free(tmp);
                break;
            }
            prev = &cur->next;
            cur = cur->next;
        }
    }
    return found ? 0 : -1;
}

char **graph_neighbors(Graph *g, const char *id, int *out_count) {
    *out_count = 0;
    if (!g || !id) return NULL;
    int idx = graph_index_of(g, id);
    if (idx == -1) return NULL;
    Edge *e = g->verts[idx]->edges;
    /* contar */
    int cnt = 0;
    for (Edge *cur = e; cur; cur = cur->next) cnt++;
    if (cnt == 0) return NULL;
    char **arr = malloc(sizeof(char*) * cnt);
    int k = 0;
    for (Edge *cur = e; cur; cur = cur->next) {
        arr[k++] = strdup_safe(g->verts[cur->to]->id);
    }
    *out_count = cnt;
    return arr;
}

bool graph_has_path(Graph *g, const char *src, const char *dst) {
    if (!g || !src || !dst) return false;
    int s = graph_index_of(g, src);
    int t = graph_index_of(g, dst);
    if (s == -1 || t == -1) return false;
    if (s == t) return true;
    bool *vis = calloc(g->nverts, sizeof(bool));
    int *queue = malloc(sizeof(int) * g->nverts);
    int qh=0, qt=0;
    queue[qt++] = s; vis[s]=true;
    while (qh < qt) {
        int u = queue[qh++];
        Edge *cur = g->verts[u]->edges;
        while (cur) {
            int v = cur->to;
            if (!vis[v]) {
                if (v == t) {
                    free(vis); free(queue);
                    return true;
                }
                vis[v] = true;
                queue[qt++] = v;
            }
            cur = cur->next;
        }
    }
    free(vis); free(queue);
    return false;
}

/* Dijkstra simples O(V^2) */
int graph_dijkstra(Graph *g, const char *src, const char *dst, char ***out_path, int *out_len, double *out_dist) {
    *out_path = NULL; *out_len = 0; if (out_dist) *out_dist = 0.0;
    if (!g || !src || !dst) return -1;
    int s = graph_index_of(g, src);
    int t = graph_index_of(g, dst);
    if (s == -1 || t == -1) return -1;
    int n = g->nverts;
    double *dist = malloc(sizeof(double)*n);
    int *prev = malloc(sizeof(int)*n);
    bool *used = calloc(n, sizeof(bool));
    for (int i=0;i<n;i++) { dist[i] = DBL_MAX; prev[i] = -1; }
    dist[s] = 0.0;

    for (int k=0;k<n;k++) {
        int u = -1;
        double best = DBL_MAX;
        for (int i=0;i<n;i++) {
            if (!used[i] && dist[i] < best) { best = dist[i]; u = i; }
        }
        if (u == -1) break;
        used[u] = true;
        Edge *e = g->verts[u]->edges;
        while (e) {
            int v = e->to;
            double nd = dist[u] + e->weight;
            if (nd < dist[v]) {
                dist[v] = nd;
                prev[v] = u;
            }
            e = e->next;
        }
    }

    if (dist[t] == DBL_MAX) {
        free(dist); free(prev); free(used);
        return 1; // não achou caminho
    }

    /* reconstruir caminho */
    int stack_size = 0;
    int cur = t;
    while (cur != -1) { stack_size++; cur = prev[cur]; }
    char **path = malloc(sizeof(char*) * stack_size);
    cur = t;
    int p = stack_size - 1;
    while (cur != -1) {
        path[p--] = strdup_safe(g->verts[cur]->id);
        cur = prev[cur];
    }

    *out_path = path;
    *out_len = stack_size;
    if (out_dist) *out_dist = dist[t];

    free(dist); free(prev); free(used);
    return 0;
}
