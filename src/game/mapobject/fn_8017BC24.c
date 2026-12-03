typedef struct LNode {
    struct LNode *next;
} LNode;

void clModel_ListAppend(LNode *list, LNode *n) {
    if (list->next != 0) {
        clModel_ListAppend(list->next, n);
    } else {
        list->next = n;
    }
}
