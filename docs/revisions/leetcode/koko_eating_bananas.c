#include <stdbool.h>

// Vérifie si la vitesse v permet de tout manger en au plus h heures
static bool possible(int *piles, int n, int h, int v) {
    long long heures = 0;
    for (int i = 0; i < n; i++) heures += (piles[i] + v - 1) / v; // ceil(piles[i] / v)
    return heures <= h;
}

int minEatingSpeed(int *piles, int pilesSize, int h) {
    int g = 1, d = 1; // dichotomie sur la réponse dans [g..d]
    for (int i = 0; i < pilesSize; i++) if (piles[i] > d) d = piles[i];

    while (g < d) {
        int m = g + (d - g) / 2;
        if (possible(piles, pilesSize, h, m)) d = m;
        else g = m + 1;
    }
    return g;
}
