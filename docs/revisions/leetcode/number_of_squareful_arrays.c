#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

static int comparer(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

// Retour sur trace : compte les chemins hamiltoniens prolongeant le préfixe de taille k
static int compter(int *a, int n, bool *vu, int k, int prec) {
    if (k == n) return 1;
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (vu[i]) continue;
        if (i > 0 && a[i] == a[i - 1] && !vu[i - 1]) continue; // évite les doublons
        if (k > 0) {
            int r = sqrt(prec + a[i]);
            if (r * r != prec + a[i]) continue;
        }
        vu[i] = true;
        total += compter(a, n, vu, k + 1, a[i]);
        vu[i] = false;
    }
    return total;
}

int numSquarefulPerms(int *nums, int numsSize) {
    qsort(nums, numsSize, sizeof(int), comparer);
    bool *vu = malloc(numsSize * sizeof(bool));
    for (int i = 0; i < numsSize; i++) vu[i] = false;
    int res = compter(nums, numsSize, vu, 0, 0);
    free(vu);
    return res;
}
