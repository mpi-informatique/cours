#include <stdlib.h>

int findChampion(int n, int **edges, int edgesSize, int *edgesColSize) {
    (void)edgesColSize;
    int *entrant = calloc(n, sizeof(int));
    if (entrant == NULL)
        abort();
    for (int i = 0; i < edgesSize; i++)
        entrant[edges[i][1]]++;
    int champion = -1;
    for (int i = 0; i < n; i++) {
        if (entrant[i] == 0) {
            if (champion != -1) {
                free(entrant);
                return -1;
            }
            champion = i;
        }
    }
    free(entrant);
    return champion;
}
