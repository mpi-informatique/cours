#include <stdlib.h>

// Tri fusion sur [g..d[ : renvoie le nombre de paires (i, j) avec i < j et a[i] > 2*a[j]
int trier(int *a, int *tmp, int g, int d) {
    if (d - g <= 1) return 0;
    int m = (g + d) / 2;
    int nb = trier(a, tmp, g, m) + trier(a, tmp, m, d);

    // Comptage des paires croisées entre les deux moitiés triées
    int j = m;
    for (int i = g; i < m; i++) {
        while (j < d && a[i] > 2 * (long long)a[j]) j++; // long long évite le débordement de 2 * a[j]
        nb += j - m;
    }
    // Fusion des deux moitiés triées
    int i = g, k = g;
    j = m;
    while (i < m && j < d) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < m) tmp[k++] = a[i++];
    while (j < d) tmp[k++] = a[j++];
    for (int p = g; p < d; p++) a[p] = tmp[p];
    return nb;
}

int reversePairs(int *nums, int numsSize) {
    int *tmp = malloc((numsSize > 0 ? numsSize : 1) * sizeof(int));
    int res = trier(nums, tmp, 0, numsSize);
    free(tmp);
    return res;
}
