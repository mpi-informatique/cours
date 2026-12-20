// Parcours en profondeur : renvoie la taille de la composante connexe de (i, j)
static int aire(int **grid, int n, int p, int i, int j) {
    if (i < 0 || i >= n || j < 0 || j >= p || grid[i][j] != 1) return 0;
    grid[i][j] = 0;
    return 1 + aire(grid, n, p, i - 1, j) + aire(grid, n, p, i + 1, j)
             + aire(grid, n, p, i, j - 1) + aire(grid, n, p, i, j + 1);
}

int maxAreaOfIsland(int **grid, int gridSize, int *gridColSize) {
    int n = gridSize, p = gridColSize[0];
    int max = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p; j++) {
            int a = aire(grid, n, p, i, j);
            if (a > max) max = a;
        }
    }
    return max;
}
