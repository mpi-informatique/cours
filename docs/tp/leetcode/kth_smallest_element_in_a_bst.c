#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
// Parcours infixe : décrémente *k à chaque nœud et renvoie la k-ième valeur dès que *k atteint 0
int infixe(struct TreeNode *r, int *k) {
    if (r == NULL) return 0;
    int g = infixe(r->left, k);
    if (*k == 0) return g;
    if (--(*k) == 0) return r->val; // décrémente *k puis teste si r est le k-ième nœud
    return infixe(r->right, k);
}

int kthSmallest(struct TreeNode *root, int k) {
    return infixe(root, &k);
}
