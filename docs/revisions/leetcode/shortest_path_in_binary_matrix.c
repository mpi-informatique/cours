#include <stdlib.h>

int shortestPathBinaryMatrix(int **grid, int gridSize, int *gridColSize) {
    int n = gridSize;
    if (grid[0][0] != 0 || grid[n - 1][n - 1] != 0) return -1;

    int *fi = malloc(n * n * sizeof(int)); // coordonnées des cases dans la file BFS
    int *fj = malloc(n * n * sizeof(int));
    int debut = 0, fin = 0;
    fi[fin] = 0; fj[fin++] = 0;
    grid[0][0] = 1; // on stocke en place la distance depuis (0, 0)

    while (debut < fin) {
        int i = fi[debut], j = fj[debut++];
        int d = grid[i][j];
        if (i == n - 1 && j == n - 1) {
            free(fi); free(fj);
            return d;
        }
        for (int di = -1; di <= 1; di++) {
            for (int dj = -1; dj <= 1; dj++) {
                int x = i + di, y = j + dj;
                if (x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == 0) {
                    grid[x][y] = d + 1;
                    fi[fin] = x; fj[fin++] = y;
                }
            }
        }
    }
    free(fi); free(fj);
    return -1;
}
