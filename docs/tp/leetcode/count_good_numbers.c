// Exponentiation rapide modulaire : renvoie a^e mod m
static long long puissance(long long a, long long e, long long m) {
    long long res = 1;
    while (e > 0) {
        if (e % 2 == 1) res = (res * a) % m;
        a = (a * a) % m;
        e /= 2;
    }
    return res;
}

int countGoodNumbers(long long n) {
    long long mod = 1000000007;
    long long pairs = (n + 1) / 2; // 5 choix (0, 2, 4, 6, 8) aux indices pairs
    long long impairs = n / 2;     // 4 choix (2, 3, 5, 7) aux indices impairs
    return (puissance(5, pairs, mod) * puissance(4, impairs, mod)) % mod;
}
