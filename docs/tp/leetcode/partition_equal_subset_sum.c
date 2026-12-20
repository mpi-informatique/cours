#include <stdbool.h>
#include <stdlib.h>

bool canPartition(int *nums, int numsSize) {
    int total = 0;
    for (int i = 0; i < numsSize; i++) total += nums[i];
    if (total % 2 != 0) return false;

    int cible = total / 2;
    bool *d = malloc((cible + 1) * sizeof(bool)); // d[s] = true ssi la somme s est atteignable
    d[0] = true;
    for (int s = 1; s <= cible; s++) d[s] = false;

    // Parcours décroissant de s pour n'utiliser chaque élément qu'au plus une fois
    for (int i = 0; i < numsSize; i++)
        for (int s = cible; s >= nums[i]; s--)
            if (d[s - nums[i]]) d[s] = true;

    bool res = d[cible];
    free(d);
    return res;
}
