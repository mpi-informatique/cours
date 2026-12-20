int lengthOfLongestSubstring(char *s) {
    int dern[128]; // dern[c] = dernier indice où le caractère ASCII c a été vu
    for (int i = 0; i < 128; i++) dern[i] = -1;

    // Technique des deux pointeurs : s[debut..fin] ne contient aucun doublon
    int debut = 0;
    int max = 0;
    for (int fin = 0; s[fin] != '\0'; fin++) {
        int c = s[fin];
        if (dern[c] >= debut) debut = dern[c] + 1;
        dern[c] = fin;
        if (fin - debut + 1 > max) max = fin - debut + 1;
    }
    return max;
}
