int lengthOfLongestSubstring(char *s) {
    int der[128]; // der[c] = dernier indice où le caractère ASCII c a été vu
    for (int i = 0; i < 128; i++) der[i] = -1;

    // Invariant : s[debut..fin] ne contient aucun doublon
    int debut = 0;
    int max = 0;
    for (int fin = 0; s[fin] != '\0'; fin++) {
        int c = s[fin];
        if (der[c] >= debut) debut = der[c] + 1;
        der[c] = fin;
        if (fin - debut + 1 > max) max = fin - debut + 1;
    }
    return max;
}
