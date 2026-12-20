int lengthOfLongestSubstring(char *s) {
    // derniere[c] : dernier indice où le caractère ASCII c a été vu (-1 si jamais vu)
    int derniere[128];
    for (int i = 0; i < 128; i++) derniere[i] = -1;

    // Invariant : s[debut..fin] ne contient aucun caractère répété
    int debut = 0;
    int max = 0;
    for (int fin = 0; s[fin] != '\0'; fin++) {
        int c = s[fin];
        if (derniere[c] >= debut) debut = derniere[c] + 1;
        derniere[c] = fin;
        if (fin - debut + 1 > max) max = fin - debut + 1;
    }
    return max;
}
