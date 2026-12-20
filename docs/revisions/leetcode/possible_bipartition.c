#include <stdbool.h>
#include <stdlib.h>

bool possibleBipartition(int n, int **dislikes, int dislikesSize, int *dislikesColSize) {
    (void)dislikesColSize;
    int taille = n + 1;
    bool *g = calloc((size_t)taille * taille, sizeof(bool));
    int *couleur = calloc(taille, sizeof(int));
    int *file = malloc(taille * sizeof(int));
    if (g == NULL || couleur == NULL || file == NULL)
        abort();
    for (int i = 0; i < dislikesSize; i++) {
        int u = dislikes[i][0], v = dislikes[i][1];
        g[u * taille + v] = g[v * taille + u] = true;
    }
    bool possible = true;
    for (int s = 1; s <= n && possible; s++) {
        if (couleur[s] != 0)
            continue;
        int debut = 0, fin = 0;
        file[fin++] = s;
        couleur[s] = 1;
        while (debut < fin && possible) {
            int u = file[debut++];
            for (int v = 1; v <= n; v++) {
                if (!g[u * taille + v])
                    continue;
                if (couleur[v] == couleur[u]) {
                    possible = false;
                    break;
                }
                if (couleur[v] == 0) {
                    couleur[v] = -couleur[u];
                    file[fin++] = v;
                }
            }
        }
    }
    free(g);
    free(couleur);
    free(file);
    return possible;
}
