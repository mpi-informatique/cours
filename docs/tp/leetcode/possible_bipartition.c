#include <stdbool.h>
#include <stdlib.h>

typedef struct voisin {
    int sommet;
    struct voisin *suivant;
} voisin;

static void ajouter_voisin(voisin **adj, int u, int v) {
    voisin *m = malloc(sizeof(voisin));
    m->sommet = v;
    m->suivant = adj[u];
    adj[u] = m;
}

// Colorie la composante de u avec 1 et -1 ; renvoie false en cas de conflit
static bool colorier(voisin **adj, int *coul, int u, int c) {
    coul[u] = c;
    for (voisin *v = adj[u]; v != NULL; v = v->suivant) {
        if (coul[v->sommet] == c) return false;
        if (coul[v->sommet] == 0 && !colorier(adj, coul, v->sommet, -c)) return false;
    }
    return true;
}

bool possibleBipartition(int n, int **dislikes, int dislikesSize, int *dislikesColSize) {
    voisin **adj = malloc((n + 1) * sizeof(voisin *)); // listes d'adjacence (1..n)
    int *coul = malloc((n + 1) * sizeof(int));         // coul[u] = 0 (non vu), 1 ou -1
    for (int i = 1; i <= n; i++) {
        adj[i] = NULL;
        coul[i] = 0;
    }
    for (int i = 0; i < dislikesSize; i++) {
        ajouter_voisin(adj, dislikes[i][0], dislikes[i][1]);
        ajouter_voisin(adj, dislikes[i][1], dislikes[i][0]);
    }

    bool possible = true;
    for (int s = 1; s <= n && possible; s++)
        if (coul[s] == 0 && !colorier(adj, coul, s, 1)) possible = false;

    for (int i = 1; i <= n; i++) {
        voisin *m = adj[i];
        while (m != NULL) {
            voisin *suiv = m->suivant;
            free(m);
            m = suiv;
        }
    }
    free(adj);
    free(coul);
    return possible;
}
