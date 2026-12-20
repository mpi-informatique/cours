#include <limits.h>
#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
// Renvoie le gain maximal d'une branche descendant depuis r, et met à jour *max
static int gain(struct TreeNode *r, int *max) {
    if (r == NULL) return 0;
    int g = gain(r->left, max);
    if (g < 0) g = 0; // on ignore une branche de somme négative
    int d = gain(r->right, max);
    if (d < 0) d = 0;
    if (r->val + g + d > *max) *max = r->val + g + d; // chemin passant par r
    return r->val + (g > d ? g : d);
}

int maxPathSum(struct TreeNode *root) {
    int max = INT_MIN;
    gain(root, &max);
    return max;
}
