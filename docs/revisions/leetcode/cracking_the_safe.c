#include <stdbool.h>
#include <stdlib.h>

// Algorithme de Hierholzer : construit un cycle eulérien dans le graphe de de Bruijn
static void dfs(int u, int k, int mod, bool *vu, char *res, int *pos) {
    for (int c = 0; c < k; c++) {
        int arete = u * k + c; // mot de taille n associé à l'arête (u, (u*k+c) % mod)
        if (!vu[arete]) {
            vu[arete] = true;
            dfs(arete % mod, k, mod, vu, res, pos);
            res[(*pos)++] = '0' + c;
        }
    }
}

char *crackSafe(int n, int k) {
    int mod = 1; // nombre de sommets = k^(n-1)
    for (int i = 0; i < n - 1; i++) mod *= k;
    int total = mod * k; // nombre d'arêtes = k^n

    bool *vu = malloc(total * sizeof(bool));
    for (int i = 0; i < total; i++) vu[i] = false;
    char *res = malloc((total + n) * sizeof(char));
    int pos = 0;
    dfs(0, k, mod, vu, res, &pos);
    for (int i = 0; i < n - 1; i++) res[pos++] = '0'; // ferme le cycle avec le sommet initial
    res[pos] = '\0';
    free(vu);
    return res;
}
