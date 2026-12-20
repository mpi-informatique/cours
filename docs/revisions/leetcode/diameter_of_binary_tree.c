#include <stddef.h>

// La structure TreeNode est fournie par LeetCode.
// Renvoie la hauteur de r (-1 si vide) et met à jour le diamètre maximal *diam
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
