#include <stdlib.h>

static void inserer(int *tas, int *n, int x) {
    int i = (*n)++;
    while (i > 0 && tas[(i - 1) / 2] < x) {
        tas[i] = tas[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    tas[i] = x;
}

static int retirer(int *tas, int *n) {
    int max = tas[0], x = tas[--(*n)], i = 0;
    while (2 * i + 1 < *n) {
        int f = 2 * i + 1;
        if (f + 1 < *n && tas[f + 1] > tas[f]) f++;
        if (x >= tas[f]) break;
        tas[i] = tas[f];
        i = f;
    }
    if (*n > 0) tas[i] = x;
    return max;
}

int lastStoneWeight(int *stones, int stonesSize) {
    int *tas = malloc(stonesSize * sizeof(int)); // tas binaire max
    int n = 0;
    for (int i = 0; i < stonesSize; i++) inserer(tas, &n, stones[i]);
    while (n > 1) {
        int y = retirer(tas, &n), x = retirer(tas, &n);
        if (y > x) inserer(tas, &n, y - x);
    }
    int res = n == 1 ? tas[0] : 0;
    free(tas);
    return res;
}
