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

// Colorie la composante de u avec les couleurs 1 et -1 ; renvoie false en cas de conflit
static bool colorier(voisin **adj, int *couleur, int u, int c) {
    couleur[u] = c;
    for (voisin *v = adj[u]; v != NULL; v = v->suivant) {
        if (couleur[v->sommet] == c) return false;
        if (couleur[v->sommet] == 0 && !colorier(adj, couleur, v->sommet, -c)) return false;
    }
    return true;
}

bool possibleBipartition(int n, int **dislikes, int dislikesSize, int *dislikesColSize) {
    // Construction des listes d'adjacence (sommets numérotés de 1 à n)
    voisin **adj = malloc((n + 1) * sizeof(voisin *));
    int *couleur = malloc((n + 1) * sizeof(int)); // 0 : non colorié, 1 ou -1 : couleur
    for (int i = 1; i <= n; i++) {
        adj[i] = NULL;
        couleur[i] = 0;
    }
    for (int i = 0; i < dislikesSize; i++) {
        ajouter_voisin(adj, dislikes[i][0], dislikes[i][1]);
        ajouter_voisin(adj, dislikes[i][1], dislikes[i][0]);
    }

    // Test de 2-coloration sur chaque composante connexe
    bool possible = true;
    for (int s = 1; s <= n && possible; s++)
        if (couleur[s] == 0 && !colorier(adj, couleur, s, 1)) possible = false;

    for (int i = 1; i <= n; i++) {
        voisin *m = adj[i];
        while (m != NULL) {
            voisin *suiv = m->suivant;
            free(m);
            m = suiv;
        }
    }
    free(adj);
    free(couleur);
    return possible;
}
