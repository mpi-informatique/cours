#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
struct TreeNode *lowestCommonAncestor(struct TreeNode *root, struct TreeNode *p, struct TreeNode *q) {
    if (root == NULL || root == p || root == q) return root;
    struct TreeNode *g = lowestCommonAncestor(root->left, p, q);
    struct TreeNode *d = lowestCommonAncestor(root->right, p, q);
    if (g != NULL && d != NULL) return root; // p et q sont dans deux sous-arbres distincts
    return g != NULL ? g : d;
}
