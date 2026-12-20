#include <limits.h>
#include <stdlib.h>

int findShortestCycle(int n, int **edges, int edgesSize, int *edgesColSize) {
    (void)edgesColSize;
    int *tete = malloc(n * sizeof(int));
    size_t capacite = edgesSize > 0 ? 2 * (size_t)edgesSize : 1;
    int *voisin = malloc(capacite * sizeof(int));
    int *suivant = malloc(capacite * sizeof(int));
    int *distance = malloc(n * sizeof(int));
    int *parent = malloc(n * sizeof(int));
    int *file = malloc(n * sizeof(int));
    if (tete == NULL || voisin == NULL || suivant == NULL || distance == NULL ||
        parent == NULL || file == NULL)
        abort();
    for (int i = 0; i < n; i++)
        tete[i] = -1;
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0], v = edges[i][1];
        voisin[2 * i] = v;
        suivant[2 * i] = tete[u];
        tete[u] = 2 * i;
        voisin[2 * i + 1] = u;
        suivant[2 * i + 1] = tete[v];
        tete[v] = 2 * i + 1;
    }
    int resultat = INT_MAX;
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
            for (int a = tete[u]; a != -1; a = suivant[a]) {
                int v = voisin[a];
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    parent[v] = u;
                    file[fin++] = v;
                } else if (parent[u] != v) {
                    int longueur = distance[u] + distance[v] + 1;
                    if (longueur < resultat)
                        resultat = longueur;
                }
            }
        }
    }
    free(tete);
    free(voisin);
    free(suivant);
    free(distance);
    free(parent);
    free(file);
    return resultat == INT_MAX ? -1 : resultat;
}
