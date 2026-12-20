#include <stdlib.h>

typedef struct {
    int u, v, poids;
} arete;

static int comparer(const void *a, const void *b) {
    const arete *e1 = a, *e2 = b;
    return e1->poids - e2->poids;
}

// Union-Find : représentant de x avec compression de chemin
static int trouver(int *p, int x) {
    if (p[x] != x) p[x] = trouver(p, p[x]);
    return p[x];
}

int minCostConnectPoints(int **points, int pointsSize, int *pointsColSize) {
    int m = pointsSize * (pointsSize - 1) / 2;
    arete *a = malloc((m > 0 ? m : 1) * sizeof(arete)); // arêtes du graphe complet
    int k = 0;
    for (int i = 0; i < pointsSize; i++) {
        for (int j = i + 1; j < pointsSize; j++) {
            a[k].u = i;
            a[k].v = j;
            a[k].poids = abs(points[i][0] - points[j][0]) +
                         abs(points[i][1] - points[j][1]);
            k++;
        }
    }
    qsort(a, m, sizeof(arete), comparer);

    // Algorithme de Kruskal
    int *p = malloc(pointsSize * sizeof(int)); // p[x] = parent de x dans Union-Find
    for (int i = 0; i < pointsSize; i++) p[i] = i;

    int cout = 0, choisies = 0;
    for (int i = 0; i < m && choisies < pointsSize - 1; i++) {
        int ru = trouver(p, a[i].u), rv = trouver(p, a[i].v);
        if (ru != rv) {
            p[ru] = rv;
            cout += a[i].poids;
            choisies++;
        }
    }
    free(a);
    free(p);
    return cout;
}
