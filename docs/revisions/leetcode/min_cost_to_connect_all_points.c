#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

int minCostConnectPoints(int **points, int pointsSize, int *pointsColSize) {
    (void)pointsColSize;
    int *distance = malloc(pointsSize * sizeof(int));
    bool *choisi = calloc(pointsSize, sizeof(bool));
    if (distance == NULL || choisi == NULL)
        abort();
    for (int i = 0; i < pointsSize; i++)
        distance[i] = INT_MAX;
    distance[0] = 0;
    int cout = 0;
    for (int i = 0; i < pointsSize; i++) {
        int u = -1;
        for (int v = 0; v < pointsSize; v++)
            if (!choisi[v] && (u == -1 || distance[v] < distance[u]))
                u = v;
        choisi[u] = true;
        cout += distance[u];
        for (int v = 0; v < pointsSize; v++) {
            int d = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]);
            if (!choisi[v] && d < distance[v])
                distance[v] = d;
        }
    }
    free(distance);
    free(choisi);
    return cout;
}
