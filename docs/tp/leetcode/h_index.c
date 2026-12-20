#include <stdlib.h>

int hIndex(int *citations, int citationsSize) {
    int n = citationsSize;
    int *compte = calloc(n + 1, sizeof(int)); // compte[k] = nb d'articles ayant k citations (plafonné à n)
    for (int i = 0; i < n; i++) {
        int c = citations[i] < n ? citations[i] : n;
        compte[c]++;
    }
    int total = 0; // nombre d'articles ayant au moins h citations
    int res = 0;
    for (int h = n; h >= 0; h--) {
        total += compte[h];
        if (total >= h) {
            res = h;
            break;
        }
    }
    free(compte);
    return res;
}
