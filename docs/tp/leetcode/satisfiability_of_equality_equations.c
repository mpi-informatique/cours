#include <stdbool.h>

// Union-Find : représentant de x avec compression de chemin
static int trouver(int *p, int x) {
    if (p[x] != x) p[x] = trouver(p, p[x]);
    return p[x];
}

bool equationsPossible(char **equations, int equationsSize) {
    int p[26]; // p[x] = parent de la variable 'a' + x dans Union-Find
    for (int i = 0; i < 26; i++) p[i] = i;

    // On fusionne les classes d'équivalence des variables égales
    for (int i = 0; i < equationsSize; i++) {
        if (equations[i][1] == '=') {
            int ra = trouver(p, equations[i][0] - 'a');
            int rb = trouver(p, equations[i][3] - 'a');
            p[ra] = rb;
        }
    }
    // On vérifie qu'aucune inégalité ne relie deux variables d'une même classe
    for (int i = 0; i < equationsSize; i++)
        if (equations[i][1] == '!' && trouver(p, equations[i][0] - 'a') == trouver(p, equations[i][3] - 'a'))
            return false;
    return true;
}
