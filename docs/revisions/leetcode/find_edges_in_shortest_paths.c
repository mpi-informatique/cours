#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int sommet;
    long long distance;
} element;

static void inserer(element *tas, int *taille, element e) {
    int i = (*taille)++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (tas[parent].distance <= e.distance)
            break;
        tas[i] = tas[parent];
        i = parent;
    }
    tas[i] = e;
}

static element retirer(element *tas, int *taille) {
    element minimum = tas[0];
    element dernier = tas[--*taille];
    int i = 0;
    while (2 * i + 1 < *taille) {
        int fils = 2 * i + 1;
        if (fils + 1 < *taille && tas[fils + 1].distance < tas[fils].distance)
            fils++;
        if (dernier.distance <= tas[fils].distance)
            break;
        tas[i] = tas[fils];
        i = fils;
    }
    if (*taille > 0)
        tas[i] = dernier;
    return minimum;
}

static void dijkstra(int n, int m, int **edges, int *tete, int *suivant,
                     int depart, long long *distance) {
    element *tas = malloc((2 * (size_t)m + 1) * sizeof(element));
    if (tas == NULL)
        abort();
    for (int i = 0; i < n; i++)
        distance[i] = LLONG_MAX / 4;
    distance[depart] = 0;
    int taille = 0;
    inserer(tas, &taille, (element){depart, 0});
    while (taille > 0) {
        element e = retirer(tas, &taille);
        if (e.distance != distance[e.sommet])
            continue;
        for (int a = tete[e.sommet]; a != -1; a = suivant[a]) {
            int *arete = edges[a / 2];
            int v = a % 2 == 0 ? arete[1] : arete[0];
            long long d = e.distance + arete[2];
            if (d < distance[v]) {
                distance[v] = d;
                inserer(tas, &taille, (element){v, d});
            }
        }
    }
    free(tas);
}

bool *findAnswer(int n, int **edges, int edgesSize, int *edgesColSize, int *returnSize) {
    (void)edgesColSize;
    int *tete = malloc(n * sizeof(int));
    size_t capacite = edgesSize > 0 ? (size_t)edgesSize : 1;
    int *suivant = malloc(2 * capacite * sizeof(int));
    long long *debut = malloc(n * sizeof(long long));
    long long *fin = malloc(n * sizeof(long long));
    bool *reponse = malloc(capacite * sizeof(bool));
    if (tete == NULL || suivant == NULL || debut == NULL || fin == NULL || reponse == NULL)
        abort();
    for (int i = 0; i < n; i++)
        tete[i] = -1;
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0], v = edges[i][1];
        suivant[2 * i] = tete[u];
        tete[u] = 2 * i;
        suivant[2 * i + 1] = tete[v];
        tete[v] = 2 * i + 1;
    }
    dijkstra(n, edgesSize, edges, tete, suivant, 0, debut);
    dijkstra(n, edgesSize, edges, tete, suivant, n - 1, fin);
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0], v = edges[i][1], poids = edges[i][2];
        reponse[i] = debut[n - 1] != LLONG_MAX / 4 &&
            (debut[u] + poids + fin[v] == debut[n - 1] ||
             debut[v] + poids + fin[u] == debut[n - 1]);
    }
    *returnSize = edgesSize;
    free(tete);
    free(suivant);
    free(debut);
    free(fin);
    return reponse;
}
