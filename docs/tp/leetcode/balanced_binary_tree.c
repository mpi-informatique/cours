#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
// Renvoie la hauteur de r (-1 si vide), ou -2 si r n'est pas équilibré
static int hauteur(struct TreeNode *r) {
    if (r == NULL) return -1;
    int hg = hauteur(r->left);
    if (hg == -2) return -2;
    int hd = hauteur(r->right);
    if (hd == -2 || abs(hg - hd) > 1) return -2;
    return 1 + (hg > hd ? hg : hd);
}

bool isBalanced(struct TreeNode *root) {
    return hauteur(root) != -2;
}
