#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
// Renvoie la hauteur de r (-1 si vide) et met à jour le diamètre maximal *diam
// On peut aussi renvoyer un struct contenant la hauteur et le diamètre.
static int hauteur(struct TreeNode *r, int *diam) {
    if (r == NULL) return -1;
    int hg = hauteur(r->left, diam);
    int hd = hauteur(r->right, diam);
    if (hg + hd + 2 > *diam) *diam = hg + hd + 2; // chemin passant par r
    return 1 + (hg > hd ? hg : hd);
}

int diameterOfBinaryTree(struct TreeNode *root) {
    int diam = 0;
    hauteur(root, &diam);
    return diam;
}
