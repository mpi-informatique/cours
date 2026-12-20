#include <stdlib.h>

static int min(int a, int b) {
    return a < b ? a : b;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

int trap(int *height, int heightSize) {
    if (heightSize == 0) return 0;

    int *mg = malloc(heightSize * sizeof(int)); // mg[i] = hauteur max sur [0..i]
    int *md = malloc(heightSize * sizeof(int)); // md[i] = hauteur max sur [i..n-1]

    mg[0] = height[0];
    for (int i = 1; i < heightSize; i++) mg[i] = max(mg[i - 1], height[i]);

    md[heightSize - 1] = height[heightSize - 1];
    for (int i = heightSize - 2; i >= 0; i--) md[i] = max(md[i + 1], height[i]);

    // L'eau retenue au-dessus de i atteint min(mg[i], md[i])
    int eau = 0;
    for (int i = 0; i < heightSize; i++) eau += min(mg[i], md[i]) - height[i];

    free(mg);
    free(md);
    return eau;
}
