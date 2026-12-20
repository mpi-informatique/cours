#include <stdlib.h>

int findChampion(int n, int **edges, int edgesSize, int *edgesColSize) {
    int *d = malloc(n * sizeof(int)); // d[u] = degré entrant de u
    for (int i = 0; i < n; i++) d[i] = 0;
    for (int i = 0; i < edgesSize; i++) d[edges[i][1]]++;

    // Le champion existe ssi un seul sommet a un degré entrant nul
    int champion = -1;
    for (int i = 0; i < n; i++) {
        if (d[i] == 0) {
            if (champion != -1) {
                free(d);
                return -1;
            }
            champion = i;
        }
    }
    free(d);
    return champion;
}
