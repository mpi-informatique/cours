#include <stdlib.h>
#include <string.h>

// Étend le palindrome centré sur s[i..j] et met à jour le meilleur trouvé
static void etendre(char *s, int n, int i, int j, int *debut, int *taille) {
    while (i >= 0 && j < n && s[i] == s[j]) {
        if (j - i + 1 > *taille) {
            *debut = i;
            *taille = j - i + 1;
        }
        i--;
        j++;
    }
}

char *longestPalindrome(char *s) {
    int n = strlen(s);
    int debut = 0;
    int taille = 0;
    for (int c = 0; c < n; c++) {
        etendre(s, n, c, c, &debut, &taille);     // palindromes de taille impaire
        etendre(s, n, c, c + 1, &debut, &taille); // palindromes de taille paire
    }

    char *resultat = malloc((taille + 1) * sizeof(char));
    for (int k = 0; k < taille; k++) resultat[k] = s[debut + k];
    resultat[taille] = '\0';
    return resultat;
}
