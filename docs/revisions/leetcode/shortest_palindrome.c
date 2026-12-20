#include <stdlib.h>
#include <string.h>

char *shortestPalindrome(char *s) {
    int n = (int)strlen(s);
    char *t = malloc((size_t)(2 * n + 2));
    int *bord = calloc((size_t)(2 * n + 1), sizeof(int));
    if (t == NULL || bord == NULL)
        abort();
    memcpy(t, s, (size_t)n);
    t[n] = '#';
    for (int i = 0; i < n; i++)
        t[n + 1 + i] = s[n - 1 - i];
    t[2 * n + 1] = '\0';
    for (int i = 1; i < 2 * n + 1; i++) {
        int j = bord[i - 1];
        while (j > 0 && t[i] != t[j])
            j = bord[j - 1];
        if (t[i] == t[j])
            j++;
        bord[i] = j;
    }
    int prefixe = bord[2 * n];
    int ajout = n - prefixe;
    char *resultat = malloc((size_t)(n + ajout + 1));
    if (resultat == NULL)
        abort();
    for (int i = 0; i < ajout; i++)
        resultat[i] = s[n - 1 - i];
    memcpy(resultat + ajout, s, (size_t)n + 1);
    free(t);
    free(bord);
    return resultat;
}
