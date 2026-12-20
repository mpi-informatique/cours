#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool isValid(char *s) {
    int n = strlen(s);
    char *pile = malloc((n > 0 ? n : 1) * sizeof(char));
    int t = 0; // sommet de la pile
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') pile[t++] = c;
        else {
            if (t == 0) {
                free(pile);
                return false;
            }
            char o = pile[--t];
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{')) {
                free(pile);
                return false;
            }
        }
    }
    free(pile);
    return t == 0;
}
