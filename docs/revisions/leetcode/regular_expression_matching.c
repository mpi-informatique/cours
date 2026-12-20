#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool isMatch(char *s, char *p) {
    int n = strlen(s), m = strlen(p);
    int w = m + 1;
    bool *d = malloc((n + 1) * w * sizeof(bool)); // d[i*w + j] = s[0..i-1] reconnu par p[0..j-1]
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) d[i * w + j] = false;

    d[0] = true;
    for (int j = 2; j <= m; j++)
        if (p[j - 1] == '*') d[j] = d[j - 2]; // x* peut reconnaître le mot vide

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '*') {
                bool zero = d[i * w + j - 2]; // 0 répétition de p[j-2]
                bool plus = (p[j - 2] == '.' || p[j - 2] == s[i - 1]) && d[(i - 1) * w + j];
                d[i * w + j] = zero || plus;
            } else if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                d[i * w + j] = d[(i - 1) * w + j - 1];
            }
        }
    }
    bool res = d[n * w + m];
    free(d);
    return res;
}
