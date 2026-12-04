/* ---- RaceDigitListErase.cpp ---- */
#define RACE_DIGIT_LIST_ERASE_DEFINITION
#include "game/RaceDigitListPrivate.h"

static inline void UnlinkRange(RaceDigitNode *head, RaceDigitNode *last) {
    RaceDigitNode *tail = last->prev;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
}

extern "C" RaceDigitIterator DigitListBase_Erase(RaceDigitList *self,
        RaceDigitIterator first, RaceDigitIterator last) {
    if (first == last) return last;
    UnlinkRange(first.node, last.node);
    while (first.node != last.node) {
        RaceDigitNode *p = first.node;
        first.node = p->next;
        MemoryManager_TimedFree(p);
        --self->count;
    }
    return last;
}

/* ---- RaceDigitListInsert.cpp ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/types/size_t.h"
#include "game/RaceDigitListPrivate.h"

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

struct RaceDigitFloat {
    float value;
    RaceDigitFloat(const RaceDigitFloat &v) : value(v.value) {}
};

struct RaceDigitNodeGuard {
    RaceDigitNode **allocator;
    RaceDigitNode *node;
    RaceDigitNodeGuard(RaceDigitNode **a, RaceDigitNode *n) : allocator(a), node(n) {}
    ~RaceDigitNodeGuard() { if (node) MemoryManager_TimedFree(node); }
    RaceDigitNode *Release() {
        RaceDigitNode *p = node;
        node = 0;
        return p;
    }
};

static inline RaceDigitIterator InsertNode(RaceDigitList *self,
        RaceDigitNode *at, RaceDigitNode *node) {
    at->prev->next = node;
    node->prev = at->prev;
    at->prev = node;
    node->next = at;
    ++self->count;
    return RaceDigitIterator(node);
}

extern "C" RaceDigitIterator RaceDigitList_Insert(RaceDigitList *self,
        const RaceDigitIterator &position, const RaceDigitFloat &value) {
    RaceDigitNodeGuard guard(&self->last, (RaceDigitNode *)Alloc(sizeof(RaceDigitNode)));
    new (&guard.node->value) RaceDigitFloat(value);
    return InsertNode(self, position.node, guard.Release());
}
#pragma pop

/* ---- RaceDigitListInit.cpp ---- */
#pragma push
#pragma exceptions off
#include "game/RaceDigitListPrivate.h"

extern "C" void DigitListBase_ctor(RaceDigitList *self) {
    self->count = 0;
    RaceDigitNode *end = (RaceDigitNode *)&self->last;
    end->next = end;
    end->prev = end;
}
#pragma pop
