#include <stdbool.h>

// Analyse par descente récursive : évalue la sous-formule débutant à s[*i]
static bool eval(char *s, int *i) {
    char op = s[(*i)++];
    if (op == 't') return true;
    if (op == 'f') return false;
    (*i)++; // saute '('
    if (op == '!') {
        bool v = !eval(s, i);
        (*i)++; // saute ')'
        return v;
    }
    bool res = (op == '&'); // neutre de '&' (true) ou '|' (false)
    while (s[*i] != ')') {
        bool v = eval(s, i);
        res = (op == '&') ? (res && v) : (res || v);
        if (s[*i] == ',') (*i)++;
    }
    (*i)++; // saute ')'
    return res;
}

bool parseBoolExpr(char *expression) {
    int i = 0;
    return eval(expression, &i);
}
