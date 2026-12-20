#include <limits.h>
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

int findShortestCycle(int n, int **edges, int edgesSize, int *edgesColSize) {
    // Construction des listes d'adjacence du graphe non orienté
    voisin **adj = malloc(n * sizeof(voisin *));
    for (int i = 0; i < n; i++) adj[i] = NULL;
    for (int i = 0; i < edgesSize; i++) {
        ajouter_voisin(adj, edges[i][0], edges[i][1]);
        ajouter_voisin(adj, edges[i][1], edges[i][0]);
    }

    int *distance = malloc(n * sizeof(int));
    int *parent = malloc(n * sizeof(int));
    int *file = malloc(n * sizeof(int));
    int resultat = INT_MAX;

    // Parcours en largeur depuis chaque sommet s pour détecter les cycles passant par s
    for (int s = 0; s < n; s++) {
        for (int i = 0; i < n; i++) {
            distance[i] = -1;
            parent[i] = -1;
        }
        int debut = 0, fin = 0;
        file[fin++] = s;
        distance[s] = 0;

        while (debut < fin) {
            int u = file[debut++];
            for (voisin *m = adj[u]; m != NULL; m = m->suivant) {
                int v = m->sommet;
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    parent[v] = u;
                    file[fin++] = v;
                } else if (parent[u] != v) {
                    // Arête vers un sommet déjà atteint autre que le parent : ferme un cycle
                    int longueur = distance[u] + distance[v] + 1;
                    if (longueur < resultat) resultat = longueur;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        voisin *m = adj[i];
        while (m != NULL) {
            voisin *suiv = m->suivant;
            free(m);
            m = suiv;
        }
    }
    free(adj);
    free(distance);
    free(parent);
    free(file);
    return resultat == INT_MAX ? -1 : resultat;
}
