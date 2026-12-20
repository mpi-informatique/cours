#include <stdlib.h>
#include <string.h>

char *shortestPalindrome(char *s) {
    int n = strlen(s);
    long long base = 31, mod = 1000000007;
    long long hd = 0, hi = 0, puis = 1; // empreintes directe et inversée de s[0..i] (Rabin-Karp)
    int pref = 0;                       // taille du plus long préfixe palindrome trouvé

    for (int i = 0; i < n; i++) {
        int val = s[i] - 'a' + 1;
        hd = (hd * base + val) % mod;
        hi = (hi + val * puis) % mod;
        puis = (puis * base) % mod;
        if (hd == hi) pref = i + 1;
    }

    int ajout = n - pref; // nombre de lettres à préfixer (miroir de s[pref..n-1])
    char *res = malloc((n + ajout + 1) * sizeof(char));
    for (int i = 0; i < ajout; i++) res[i] = s[n - 1 - i];
    for (int i = 0; i < n; i++) res[ajout + i] = s[i];
    res[n + ajout] = '\0';
    return res;
}
