#include <stddef.h>

// La structure TreeNode est fournie par LeetCode.
struct TreeNode *lowestCommonAncestor(struct TreeNode *root, struct TreeNode *p, struct TreeNode *q) {
    if (root == NULL || root == p || root == q) return root;
    struct TreeNode *g = lowestCommonAncestor(root->left, p, q);
    struct TreeNode *d = lowestCommonAncestor(root->right, p, q);
    if (g != NULL && d != NULL) return root; // p et q sont dans deux sous-arbres distincts
    return g != NULL ? g : d;
}
