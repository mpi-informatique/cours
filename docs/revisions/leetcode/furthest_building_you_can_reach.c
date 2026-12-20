#include <stdlib.h>

static void inserer(int *tas, int *n, int x) {
    int i = (*n)++;
    while (i > 0 && tas[(i - 1) / 2] > x) {
        tas[i] = tas[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    tas[i] = x;
}

static int retirer(int *tas, int *n) {
    int min = tas[0], x = tas[--(*n)], i = 0;
    while (2 * i + 1 < *n) {
        int f = 2 * i + 1;
        if (f + 1 < *n && tas[f + 1] < tas[f]) f++;
        if (x <= tas[f]) break;
        tas[i] = tas[f];
        i = f;
    }
    if (*n > 0) tas[i] = x;
    return min;
}

int furthestBuilding(int *heights, int heightsSize, int bricks, int ladders) {
    int *tas = malloc(heightsSize * sizeof(int)); // tas min des montées couvertes par échelle
    int n = 0;
    for (int i = 0; i < heightsSize - 1; i++) {
        int diff = heights[i + 1] - heights[i];
        if (diff <= 0) continue;
        inserer(tas, &n, diff);
        if (n > ladders) bricks -= retirer(tas, &n); // on paie la plus petite montée en briques
        if (bricks < 0) {
            free(tas);
            return i;
        }
    }
    free(tas);
    return heightsSize - 1;
}
