#include <stdlib.h>

static int min(int a, int b) {
    return a < b ? a : b;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

int trap(int *height, int heightSize) {
    if (heightSize == 0) return 0;

    // max_gauche[i] (resp. max_droite[i]) : hauteur maximale sur [0..i] (resp. [i..n-1])
    int *max_gauche = malloc(heightSize * sizeof(int));
    int *max_droite = malloc(heightSize * sizeof(int));

    max_gauche[0] = height[0];
    for (int i = 1; i < heightSize; i++) max_gauche[i] = max(max_gauche[i - 1], height[i]);

    max_droite[heightSize - 1] = height[heightSize - 1];
    for (int i = heightSize - 2; i >= 0; i--) max_droite[i] = max(max_droite[i + 1], height[i]);

    // L'eau retenue au-dessus de i atteint min(max_gauche[i], max_droite[i])
    int eau = 0;
    for (int i = 0; i < heightSize; i++) eau += min(max_gauche[i], max_droite[i]) - height[i];

    free(max_gauche);
    free(max_droite);
    return eau;
}
