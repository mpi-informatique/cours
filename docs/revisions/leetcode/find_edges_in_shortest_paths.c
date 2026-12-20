#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct voisin {
    int sommet;
    int poids;
    struct voisin *suivant;
} voisin;

typedef struct {
    int sommet;
    long long distance;
} element;

static void ajouter_voisin(voisin **adj, int u, int v, int poids) {
    voisin *m = malloc(sizeof(voisin));
    m->sommet = v;
    m->poids = poids;
    m->suivant = adj[u];
    adj[u] = m;
}

static void inserer(element *tas, int *taille, int sommet, long long distance) {
    int i = *taille;
    (*taille)++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (tas[parent].distance <= distance)
            break;
        tas[i] = tas[parent];
        i = parent;
    }
    tas[i].sommet = sommet;
    tas[i].distance = distance;
}

static element retirer(element *tas, int *taille) {
    element minimum = tas[0];
    (*taille)--;
    element dernier = tas[*taille];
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

static void dijkstra(int n, int m, voisin **adj, int depart, long long *distance) {
    long long infini = LLONG_MAX / 4;
    for (int i = 0; i < n; i++)
        distance[i] = infini;
    distance[depart] = 0;

    element *tas = malloc((2 * m + 1) * sizeof(element));
    int taille = 0;
    inserer(tas, &taille, depart, 0);

    while (taille > 0) {
        element e = retirer(tas, &taille);
        if (e.distance != distance[e.sommet])
            continue;
        for (voisin *v = adj[e.sommet]; v != NULL; v = v->suivant) {
            long long d = e.distance + v->poids;
            if (d < distance[v->sommet]) {
                distance[v->sommet] = d;
                inserer(tas, &taille, v->sommet, d);
            }
        }
    }
    free(tas);
}

bool *findAnswer(int n, int **edges, int edgesSize, int *edgesColSize, int *returnSize) {
    voisin **adj = malloc(n * sizeof(voisin *));
    for (int i = 0; i < n; i++)
        adj[i] = NULL;
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int poids = edges[i][2];
        ajouter_voisin(adj, u, v, poids);
        ajouter_voisin(adj, v, u, poids);
    }

    long long *debut = malloc(n * sizeof(long long));
    long long *fin = malloc(n * sizeof(long long));
    dijkstra(n, edgesSize, adj, 0, debut);
    dijkstra(n, edgesSize, adj, n - 1, fin);

    long long infini = LLONG_MAX / 4;
    bool *reponse = malloc((edgesSize > 0 ? edgesSize : 1) * sizeof(bool));
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int poids = edges[i][2];
        reponse[i] = debut[n - 1] < infini &&
                     (debut[u] + poids + fin[v] == debut[n - 1] ||
                      debut[v] + poids + fin[u] == debut[n - 1]);
    }
    *returnSize = edgesSize;

    for (int i = 0; i < n; i++) {
        voisin *m = adj[i];
        while (m != NULL) {
            voisin *suiv = m->suivant;
            free(m);
            m = suiv;
        }
    }
    free(adj);
    free(debut);
    free(fin);
    return reponse;
}
