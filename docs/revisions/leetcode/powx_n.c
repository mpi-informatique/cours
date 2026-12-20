double myPow(double x, int n) {
    long long e = n; // long long pour éviter le débordement si n = INT_MIN
    if (e < 0) {
        x = 1.0 / x;
        e = -e;
    }
    // Exponentiation rapide : invariant res * x^e = x_init^|n|
    double res = 1.0;
    while (e > 0) {
        if (e % 2 == 1) res *= x;
        x *= x;
        e /= 2;
    }
    return res;
}
