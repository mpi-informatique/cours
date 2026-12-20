#include <stdlib.h>

int numIslands(char **grid, int gridSize, int *gridColSize) {
    int n = gridSize;
    int p = gridColSize[0];
    int *file = malloc(n * p * sizeof(int));
    if (file == NULL)
        abort();
    int nombre = 0;
    int di[] = {-1, 1, 0, 0};
    int dj[] = {0, 0, -1, 1};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p; j++) {
            if (grid[i][j] != '1')
                continue;
            nombre++;
            int debut = 0, fin = 0;
            file[fin++] = i * p + j;
            grid[i][j] = '0';
            while (debut < fin) {
                int u = file[debut++];
                for (int k = 0; k < 4; k++) {
                    int x = u / p + di[k], y = u % p + dj[k];
                    if (x >= 0 && x < n && y >= 0 && y < p && grid[x][y] == '1') {
                        grid[x][y] = '0';
                        file[fin++] = x * p + y;
                    }
                }
            }
        }
    }
    free(file);
    return nombre;
}
