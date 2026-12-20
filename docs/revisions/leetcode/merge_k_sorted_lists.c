#include <stddef.h>

/* La structure ListNode est fournie par LeetCode. */
static struct ListNode *fusion(struct ListNode *a, struct ListNode *b) {
    struct ListNode tete = {0, NULL};
    struct ListNode *fin = &tete;
    while (a != NULL && b != NULL) {
        if (a->val <= b->val) {
            fin->next = a;
            a = a->next;
        } else {
            fin->next = b;
            b = b->next;
        }
        fin = fin->next;
    }
    fin->next = a != NULL ? a : b;
    return tete.next;
}

static struct ListNode *fusion_intervalle(struct ListNode **lists, int debut, int fin) {
    if (debut == fin)
        return NULL;
    if (debut + 1 == fin)
        return lists[debut];
    int milieu = debut + (fin - debut) / 2;
    return fusion(fusion_intervalle(lists, debut, milieu), fusion_intervalle(lists, milieu, fin));
}

struct ListNode *mergeKLists(struct ListNode **lists, int listsSize) {
    return fusion_intervalle(lists, 0, listsSize);
}
