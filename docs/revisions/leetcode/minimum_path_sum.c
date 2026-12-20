#include <stdlib.h>

int minPathSum(int **grid, int gridSize, int *gridColSize) {
    int colonnes = gridColSize[0];
    int *d = malloc(colonnes * sizeof(int));
    if (d == NULL)
        abort();
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < colonnes; j++) {
            if (i == 0 && j == 0)
                d[j] = grid[i][j];
            else if (i == 0)
                d[j] = d[j - 1] + grid[i][j];
            else if (j == 0)
                d[j] += grid[i][j];
            else
                d[j] = (d[j] < d[j - 1] ? d[j] : d[j - 1]) + grid[i][j];
        }
    }
    int resultat = d[colonnes - 1];
    free(d);
    return resultat;
}
