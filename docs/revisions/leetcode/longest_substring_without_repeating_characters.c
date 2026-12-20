int lengthOfLongestSubstring(char *s) {
    int derniere[256];
    for (int i = 0; i < 256; i++)
        derniere[i] = -1;
    int debut = 0;
    int max = 0;
    for (int fin = 0; s[fin] != '\0'; fin++) {
        unsigned char c = (unsigned char)s[fin];
        if (derniere[c] >= debut)
            debut = derniere[c] + 1;
        derniere[c] = fin;
        if (fin - debut + 1 > max)
            max = fin - debut + 1;
    }
    return max;
}
