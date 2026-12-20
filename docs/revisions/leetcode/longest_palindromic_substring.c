#include <stdlib.h>
#include <string.h>

char *longestPalindrome(char *s) {
    int n = (int)strlen(s);
    int debut = 0;
    int longueur = 0;
    for (int centre = 0; centre < 2 * n - 1; centre++) {
        int i = centre / 2;
        int j = i + centre % 2;
        while (i >= 0 && j < n && s[i] == s[j]) {
            if (j - i + 1 > longueur) {
                debut = i;
                longueur = j - i + 1;
            }
            i--;
            j++;
        }
    }
    char *resultat = malloc((size_t)longueur + 1);
    if (resultat == NULL)
        abort();
    memcpy(resultat, s + debut, (size_t)longueur);
    resultat[longueur] = '\0';
    return resultat;
}
