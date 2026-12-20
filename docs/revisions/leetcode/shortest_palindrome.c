#include <stdlib.h>
#include <string.h>

char *shortestPalindrome(char *s) {
    int n = strlen(s);
    long long base = 31;
    long long mod = 1000000007;
    long long h_direct = 0;
    long long h_inverse = 0;
    long long puissance = 1;
    int prefixe = 0;

    for (int i = 0; i < n; i++) {
        int val = s[i] - 'a' + 1;
        h_direct = (h_direct * base + val) % mod;
        h_inverse = (h_inverse + val * puissance) % mod;
        puissance = (puissance * base) % mod;
        if (h_direct == h_inverse)
            prefixe = i + 1;
    }

    int ajout = n - prefixe;
    char *resultat = malloc((n + ajout + 1) * sizeof(char));
    for (int i = 0; i < ajout; i++)
        resultat[i] = s[n - 1 - i];
    for (int i = 0; i < n; i++)
        resultat[ajout + i] = s[i];
    resultat[n + ajout] = '\0';
    return resultat;
}
