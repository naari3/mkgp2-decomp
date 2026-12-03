typedef struct Link {
    struct Link *next;
} Link;

typedef struct Owner {
    unsigned char pad[0x38];
    Link *head;
} Owner;

extern int g_bboxEntryCount;
extern void MemoryManager_TimedFree(void *p);

void BBox_FreeEntries(Owner *o) {
    Link *l = o->head;
    while (l != 0) {
        Link *next = l->next;
        if (l != 0) {
            g_bboxEntryCount--;
            MemoryManager_TimedFree(l);
        }
        l = next;
    }
    o->head = 0;
}
