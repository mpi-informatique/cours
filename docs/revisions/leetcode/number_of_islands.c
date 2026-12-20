// Parcours en profondeur : marque toute l'île contenant (i, j) en remplaçant '1' par '0'
static void parcourir(char **grid, int n, int p, int i, int j) {
    if (i < 0 || i >= n || j < 0 || j >= p || grid[i][j] != '1') return;
    grid[i][j] = '0';
    parcourir(grid, n, p, i - 1, j);
    parcourir(grid, n, p, i + 1, j);
    parcourir(grid, n, p, i, j - 1);
    parcourir(grid, n, p, i, j + 1);
}

int numIslands(char **grid, int gridSize, int *gridColSize) {
    int n = gridSize;
    int p = gridColSize[0];
    int nombre = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p; j++) {
            if (grid[i][j] == '1') {
                nombre++;
                parcourir(grid, n, p, i, j);
            }
        }
    }
    return nombre;
}
