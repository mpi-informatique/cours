#include <stdbool.h>

// Vérifie si l'on peut découper en au plus k tranches de somme <= limite
static bool possible(int *nums, int n, int k, int limite) {
    int tranches = 1, somme = 0;
    for (int i = 0; i < n; i++) {
        if (somme + nums[i] > limite) {
            tranches++;
            somme = nums[i];
        } else somme += nums[i];
    }
    return tranches <= k;
}

int splitArray(int *nums, int numsSize, int k) {
    int g = 0, d = 0; // dichotomie sur la réponse dans [max(nums)..sum(nums)]
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] > g) g = nums[i];
        d += nums[i];
    }
    while (g < d) {
        int m = g + (d - g) / 2;
        if (possible(nums, numsSize, k, m)) d = m;
        else g = m + 1;
    }
    return g;
}
