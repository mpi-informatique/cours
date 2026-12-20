#include <stdlib.h>
#include <string.h>

char *shortestPalindrome(char *s) {
    int n = strlen(s);
    long long base = 31;
    long long mod = 1000000007;
    // Hachage déroulant (Rabin-Karp) du préfixe s[0..i] dans les deux sens
    long long h_direct = 0, h_inverse = 0, puissance = 1;
    int prefixe = 0; // taille du plus long préfixe palindrome trouvé

    for (int i = 0; i < n; i++) {
        int val = s[i] - 'a' + 1;
        h_direct = (h_direct * base + val) % mod;
        h_inverse = (h_inverse + val * puissance) % mod;
        puissance = (puissance * base) % mod;
        if (h_direct == h_inverse) prefixe = i + 1;
    }

    // On ajoute en tête le miroir du suffixe restant s[prefixe..n-1]
    int ajout = n - prefixe;
    char *resultat = malloc((n + ajout + 1) * sizeof(char));
    for (int i = 0; i < ajout; i++) resultat[i] = s[n - 1 - i];
    for (int i = 0; i < n; i++) resultat[ajout + i] = s[i];
    resultat[n + ajout] = '\0';
    return resultat;
}
