#include <stddef.h>

/* La structure ListNode est fournie par LeetCode. */
struct ListNode *mergeTwoLists(struct ListNode *list1, struct ListNode *list2) {
    struct ListNode tete = {0, NULL};
    struct ListNode *fin = &tete;
    while (list1 != NULL && list2 != NULL) {
        if (list1->val <= list2->val) {
            fin->next = list1;
            list1 = list1->next;
        } else {
            fin->next = list2;
            list2 = list2->next;
        }
        fin = fin->next;
    }
    fin->next = list1 != NULL ? list1 : list2;
    return tete.next;
}
