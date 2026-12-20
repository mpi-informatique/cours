static int min(int a, int b) {
    return a < b ? a : b;
}

int minPathSum(int **grid, int gridSize, int *gridColSize) {
    int n = gridSize;
    int p = gridColSize[0];
    // On stocke en place dans grid[i][j] le coût minimal pour atteindre (i, j)
    for (int j = 1; j < p; j++) grid[0][j] += grid[0][j - 1];
    for (int i = 1; i < n; i++) grid[i][0] += grid[i - 1][0];
    for (int i = 1; i < n; i++)
        for (int j = 1; j < p; j++)
            grid[i][j] += min(grid[i - 1][j], grid[i][j - 1]);
    return grid[n - 1][p - 1];
}
