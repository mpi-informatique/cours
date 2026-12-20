#include <stdbool.h>
#include <stdlib.h>

int *gardenNoAdj(int n, int **paths, int pathsSize, int *pathsColSize, int *returnSize) {
    int *adj = malloc(3 * (n + 1) * sizeof(int)); // degré <= 3 : voisins de u en adj[3*u + 0..2]
    int *deg = malloc((n + 1) * sizeof(int));     // deg[u] = nombre de voisins de u
    for (int i = 1; i <= n; i++) deg[i] = 0;
    for (int i = 0; i < pathsSize; i++) {
        int u = paths[i][0], v = paths[i][1];
        adj[3 * u + deg[u]++] = v;
        adj[3 * v + deg[v]++] = u;
    }

    // Coloration gloutonne : au plus 3 voisins, donc l'une des 4 couleurs est libre
    int *coul = malloc(n * sizeof(int)); // coul[u - 1] = couleur du sommet u (1..4)
    for (int i = 0; i < n; i++) coul[i] = 0;
    for (int u = 1; u <= n; u++) {
        bool pris[5] = {false, false, false, false, false};
        for (int k = 0; k < deg[u]; k++) pris[coul[adj[3 * u + k] - 1]] = true;
        int c = 1;
        while (pris[c]) c++;
        coul[u - 1] = c;
    }
    *returnSize = n;
    free(adj);
    free(deg);
    return coul;
}
