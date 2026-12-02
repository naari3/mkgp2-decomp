/* Out-of-line list/timer helpers of SpriteHandle.cpp. Included at four places
 * (SH_LIST_PART 0..3) so that each lands in its generation slot; under -sym on
 * they share this file's .text section after the main file's. */
#if SH_LIST_PART == 0
extern "C" ProfTimer *dtor_80122068(ProfTimer *t, short flag) {
    if (t != 0) {
        lbl_80657208[t->slot] += (float)(((OSGetTick() - t->start) * 8) /
            ((*(unsigned int *)0x800000F8 / 4) / 125000)) / lbl_806D6D9C;
        if (flag > 0) {
            MemoryManager_TimedFree(t);
        }
    }
    return t;
}

#elif SH_LIST_PART == 1

extern "C" void *dtor_80122120(void *self, short flag) {
    if (self != 0) {
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#elif SH_LIST_PART == 2

extern "C" void fn_8012215C(LIter *ret, LListImp *l, LIter *it) {
    LNode *p = it->n;
    LNode *next = p->next;
    LNode *prev = p->prev;
    it->n = next;
    prev->next = next;
    p->next->prev = p->prev;
    MemoryManager_TimedFree(p);
    LNode *r = it->n;
    int c = l->count;
    l->count = --c;
    ret->n = r;
}

#else

extern "C" LListImp *fn_801221D4(LListImp *l) {
    DoublyLinkedList_Init(l);
    return l;
}

extern "C" void fn_80122204(void) {
    __destroy_arr(SpriteHandle_bss_80657234, (void *)fn_8012223C, 0xC, 8);
}

extern "C" LList *fn_8012223C(LList *l, short flag) {
    if (l != 0) {
        l->~LList();
        if (flag > 0) {
            MemoryManager_TimedFree(l);
        }
    }
    return l;
}

extern "C" LListImp *fn_801222F0(LListImp *l) {
    fn_80122320(l);
    return l;
}

extern "C" void fn_80122320(LListImp *l) {
    LNode *e;
    l->count = 0;
    e = &l->end;
    e->next = e;
    e->prev = e;
}

#endif
