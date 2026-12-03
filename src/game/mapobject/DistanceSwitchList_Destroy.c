#include "game/types/Node.h"

typedef struct List {
    Node *head;
} List;

extern void MemoryManager_TimedFree(void *p);

List *DistanceSwitchList_Destroy(List *self, short flag) {
    if (self) {
        Node *p = self->head;
        while (p) {
            Node *next = p->next;
            if (p) {
                MemoryManager_TimedFree(p);
            }
            p = next;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
