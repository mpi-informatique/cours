#include <stdbool.h>
#include <stdlib.h>

// Parcours en profondeur depuis la salle u
static void visiter(int **rooms, int *roomsColSize, bool *vu, int u) {
    vu[u] = true;
    for (int i = 0; i < roomsColSize[u]; i++)
        if (!vu[rooms[u][i]]) visiter(rooms, roomsColSize, vu, rooms[u][i]);
}

bool canVisitAllRooms(int **rooms, int roomsSize, int *roomsColSize) {
    bool *vu = malloc(roomsSize * sizeof(bool)); // vu[u] = true si la salle u est accessible
    for (int i = 0; i < roomsSize; i++) vu[i] = false;
    visiter(rooms, roomsColSize, vu, 0);

    bool ok = true;
    for (int i = 0; i < roomsSize; i++) if (!vu[i]) ok = false;
    free(vu);
    return ok;
}
