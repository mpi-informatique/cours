#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct voisin {
    int sommet, poids;
    struct voisin *suivant;
} voisin;

typedef struct {
    int sommet;
    long long distance;
} element; // élément du tas binaire min (file de priorité)

static void ajouter_voisin(voisin **adj, int u, int v, int poids) {
    voisin *m = malloc(sizeof(voisin));
    m->sommet = v;
    m->poids = poids;
    m->suivant = adj[u];
    adj[u] = m;
}

// Insère (sommet, distance) dans le tas min par percolation vers le haut
static void inserer(element *tas, int *taille, int sommet, long long distance) {
    int i = *taille;
    (*taille)++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (tas[parent].distance <= distance) break;
        tas[i] = tas[parent];
        i = parent;
    }
    tas[i].sommet = sommet;
    tas[i].distance = distance;
}

// Extrait le minimum du tas min par percolation vers le bas
static element retirer(element *tas, int *taille) {
    element minimum = tas[0];
    (*taille)--;
    element dernier = tas[*taille];
    int i = 0;
    while (2 * i + 1 < *taille) {
        int fils = 2 * i + 1;
        if (fils + 1 < *taille && tas[fils + 1].distance < tas[fils].distance) fils++;
        if (dernier.distance <= tas[fils].distance) break;
        tas[i] = tas[fils];
        i = fils;
    }
    if (*taille > 0) tas[i] = dernier;
    return minimum;
}

// Algorithme de Dijkstra depuis depart ; résultats dans dist[0..n-1]
static void dijkstra(int n, int m, voisin **adj, int depart, long long *dist) {
    long long infini = LLONG_MAX / 4; // évite tout débordement lors des additions
    for (int i = 0; i < n; i++) dist[i] = infini;
    dist[depart] = 0;

    element *tas = malloc((2 * m + 1) * sizeof(element));
    int taille = 0;
    inserer(tas, &taille, depart, 0);

    while (taille > 0) {
        element e = retirer(tas, &taille);
        if (e.distance != dist[e.sommet]) continue; // entrée obsolète
        for (voisin *v = adj[e.sommet]; v != NULL; v = v->suivant) {
            long long d = e.distance + v->poids;
            if (d < dist[v->sommet]) {
                dist[v->sommet] = d;
                inserer(tas, &taille, v->sommet, d);
            }
        }
    }
    free(tas);
}

bool *findAnswer(int n, int **edges, int edgesSize, int *edgesColSize, int *returnSize) {
    voisin **adj = malloc(n * sizeof(voisin *)); // listes d'adjacence
    for (int i = 0; i < n; i++) adj[i] = NULL;
    for (int i = 0; i < edgesSize; i++) {
        ajouter_voisin(adj, edges[i][0], edges[i][1], edges[i][2]);
        ajouter_voisin(adj, edges[i][1], edges[i][0], edges[i][2]);
    }

    long long *d0 = malloc(n * sizeof(long long)); // d0[u] = distance minimale depuis 0
    long long *dn = malloc(n * sizeof(long long)); // dn[u] = distance minimale depuis n - 1
    dijkstra(n, edgesSize, adj, 0, d0);
    dijkstra(n, edgesSize, adj, n - 1, dn);

    // Une arête (u, v) appartient à un plus court chemin ssi d(0,u) + w + d(v,n-1) = d(0,n-1)
    long long infini = LLONG_MAX / 4;
    bool *rep = malloc((edgesSize > 0 ? edgesSize : 1) * sizeof(bool));
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0], v = edges[i][1], poids = edges[i][2];
        rep[i] = d0[n - 1] < infini &&
                 (d0[u] + poids + dn[v] == d0[n - 1] ||
                  d0[v] + poids + dn[u] == d0[n - 1]);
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
    free(d0);
    free(dn);
    return rep;
}
