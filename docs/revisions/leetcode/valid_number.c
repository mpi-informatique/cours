#include <stdbool.h>

// Automate fini déterministe à 8 états ; classes : 0=signe, 1=chiffre, 2=point, 3=exposant
bool isNumber(char *s) {
    int t[8][4] = {
        { 1,  2,  3, -1}, // 0 : début
        {-1,  2,  3, -1}, // 1 : signe de la mantisse
        {-1,  2,  4,  5}, // 2 : partie entière (acceptant)
        {-1,  4, -1, -1}, // 3 : point sans chiffre avant
        {-1,  4, -1,  5}, // 4 : partie décimale (acceptant)
        { 6,  7, -1, -1}, // 5 : exposant e/E
        {-1,  7, -1, -1}, // 6 : signe de l'exposant
        {-1,  7, -1, -1}  // 7 : chiffres de l'exposant (acceptant)
    };
    int q = 0; // état courant de l'automate
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        int cl = -1;
        if (c == '+' || c == '-') cl = 0;
        else if (c >= '0' && c <= '9') cl = 1;
        else if (c == '.') cl = 2;
        else if (c == 'e' || c == 'E') cl = 3;
        if (cl == -1 || t[q][cl] == -1) return false;
        q = t[q][cl];
    }
    return q == 2 || q == 4 || q == 7;
}
