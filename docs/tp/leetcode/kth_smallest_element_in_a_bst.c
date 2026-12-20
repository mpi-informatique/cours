#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
// Parcours infixe : décrémente *k à chaque nœud et stocke la k-ième valeur dans *res
static void infixe(struct TreeNode *r, int *k, int *res) {
    if (r == NULL || *k == 0) return;
    infixe(r->left, k, res);
    if (--(*k) == 0) {
        *res = r->val;
        return;
    }
    infixe(r->right, k, res);
}

int kthSmallest(struct TreeNode *root, int k) {
    int res = 0;
    infixe(root, &k, &res);
    return res;
}
