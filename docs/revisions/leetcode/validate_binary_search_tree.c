#include <limits.h>
#include <stdbool.h>
#include <stddef.h>

// La structure TreeNode est fournie par LeetCode.
// Vérifie que toutes les clés de r sont strictement dans ]min, max[
static bool verifier(struct TreeNode *r, long long min, long long max) {
    if (r == NULL) return true;
    if (r->val <= min || r->val >= max) return false;
    return verifier(r->left, min, r->val) && verifier(r->right, r->val, max);
}

bool isValidBST(struct TreeNode *root) {
    return verifier(root, LLONG_MIN, LLONG_MAX);
}
