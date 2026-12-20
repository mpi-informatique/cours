#include <stdlib.h>

typedef struct {
    int u;
    int v;
    int poids;
} arete;

static int comparer(const void *a, const void *b) {
    const arete *e1 = a;
    const arete *e2 = b;
    return e1->poids - e2->poids;
}

// Union-Find : représentant de x avec compression de chemin
static int trouver(int *parent, int x) {
    if (parent[x] != x) parent[x] = trouver(parent, parent[x]);
    return parent[x];
}

int minCostConnectPoints(int **points, int pointsSize, int *pointsColSize) {
    // Construction puis tri par poids croissant des arêtes du graphe complet
    int m = pointsSize * (pointsSize - 1) / 2;
    arete *aretes = malloc((m > 0 ? m : 1) * sizeof(arete));
    int k = 0;
    for (int i = 0; i < pointsSize; i++) {
        for (int j = i + 1; j < pointsSize; j++) {
            aretes[k].u = i;
            aretes[k].v = j;
            aretes[k].poids = abs(points[i][0] - points[j][0]) +
                              abs(points[i][1] - points[j][1]);
            k++;
        }
    }
    qsort(aretes, m, sizeof(arete), comparer);

    // Algorithme de Kruskal : on ajoute les arêtes reliant deux composantes distinctes
    int *parent = malloc(pointsSize * sizeof(int));
    for (int i = 0; i < pointsSize; i++) parent[i] = i;

    int cout = 0;
    int choisies = 0;
    for (int i = 0; i < m && choisies < pointsSize - 1; i++) {
        int ru = trouver(parent, aretes[i].u);
        int rv = trouver(parent, aretes[i].v);
        if (ru != rv) {
            parent[ru] = rv;
            cout += aretes[i].poids;
            choisies++;
        }
    }
    free(aretes);
    free(parent);
    return cout;
}
