#include <stdlib.h>

int coinChange(int *coins, int coinsSize, int amount) {
    int inf = amount + 1;
    int *d = malloc((amount + 1) * sizeof(int)); // d[s] = nombre minimal de pièces pour s
    d[0] = 0;
    for (int s = 1; s <= amount; s++) d[s] = inf;

    for (int s = 1; s <= amount; s++) {
        for (int i = 0; i < coinsSize; i++) {
            int c = coins[i];
            if (c <= s && d[s - c] + 1 < d[s]) d[s] = d[s - c] + 1;
        }
    }
    int res = d[amount] == inf ? -1 : d[amount];
    free(d);
    return res;
}
