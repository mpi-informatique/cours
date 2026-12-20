#include <stddef.h>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
// Fusionne deux listes chaînées triées
static struct ListNode *fusion(struct ListNode *a, struct ListNode *b) {
    if (a == NULL) return b;
    if (b == NULL) return a;
    if (a->val <= b->val) {
        a->next = fusion(a->next, b);
        return a;
    }
    b->next = fusion(a, b->next);
    return b;
}

// Diviser pour régner : fusionne les listes d'indices [debut, fin[
static struct ListNode *fusion_intervalle(struct ListNode **lists, int debut, int fin) {
    if (debut == fin) return NULL;
    if (debut + 1 == fin) return lists[debut];
    int milieu = (debut + fin) / 2;
    struct ListNode *gauche = fusion_intervalle(lists, debut, milieu);
    struct ListNode *droite = fusion_intervalle(lists, milieu, fin);
    return fusion(gauche, droite);
}

struct ListNode *mergeKLists(struct ListNode **lists, int listsSize) {
    return fusion_intervalle(lists, 0, listsSize);
}
