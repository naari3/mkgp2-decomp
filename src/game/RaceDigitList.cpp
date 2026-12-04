/*
 * The digit list and float list helpers of the race HUD and
 * RaceDigits_BuildPositions with its static initializer, 0x80247B8C..
 * 0x80248028: one unit, ended by the initializer.
 */
#define RACE_DIGIT_LIST_ERASE_DEFINITION
#include "game/RaceFloatListPrivate.h"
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

#pragma push
#pragma use_lmw_stmw on
#include "game/types/size_t.h"
#include "game/RaceDigitListPrivate.h"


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

#pragma push
#pragma use_lmw_stmw on
#include "game/RaceFloatListPrivate.h"

extern "C" void DigitListMid_Init(RaceFloatList *self, unsigned int count, const float *value) {
    while (count) {
        {
            RaceFloatNode *end=self->End();
            RaceFloatNodeGuard guard(&self->last,(RaceFloatNode *)Alloc(sizeof(RaceFloatNode)));
            new (&guard.node->value) float(*value);
            RaceFloatNode *node=guard.Release();
            end->prev->next=node;
            node->prev=end->prev;
            end->prev=node;
            node->next=end;
            self->count++;
        }
        count--;
    }
}
#pragma pop

/* Build the repeated horizontal/vertical offsets used by the digit HUD. */
#include "game/RaceDigitsPrivate.h"
extern "C" void RaceDigits_BuildPositions() {
    g_recDigitOffsets[0][1][0]=11.0f+g_recDigitOffsets[0][0][0];
    g_recDigitOffsets[0][2][0]=11.0f+g_recDigitOffsets[0][1][0];
    g_recDigitOffsets[0][3][0]=7.0f+g_recDigitOffsets[0][2][0];
    g_recDigitOffsets[0][4][0]=11.0f+g_recDigitOffsets[0][3][0];
    g_recDigitOffsets[0][5][0]=11.0f+g_recDigitOffsets[0][4][0];
    g_recDigitOffsets[0][6][0]=7.0f+g_recDigitOffsets[0][5][0];
    g_recDigitOffsets[0][7][0]=11.0f+g_recDigitOffsets[0][6][0];
    g_recDigitOffsets[0][8][0]=11.0f+g_recDigitOffsets[0][7][0];
    g_recDigitOffsets[0][9][0]=11.0f+g_recDigitOffsets[0][8][0];
    g_recDigitOffsets[1][1][0]=11.0f+g_recDigitOffsets[1][0][0];
    g_recDigitOffsets[1][2][0]=11.0f+g_recDigitOffsets[1][1][0];
    g_recDigitOffsets[1][3][0]=7.0f+g_recDigitOffsets[1][2][0];
    g_recDigitOffsets[1][4][0]=11.0f+g_recDigitOffsets[1][3][0];
    g_recDigitOffsets[1][5][0]=11.0f+g_recDigitOffsets[1][4][0];
    g_recDigitOffsets[1][6][0]=7.0f+g_recDigitOffsets[1][5][0];
    g_recDigitOffsets[1][7][0]=11.0f+g_recDigitOffsets[1][6][0];
    g_recDigitOffsets[1][8][0]=11.0f+g_recDigitOffsets[1][7][0];
    g_recDigitOffsets[1][9][0]=11.0f+g_recDigitOffsets[1][8][0];
    g_recDigitOffsets[2][1][0]=24.0f+g_recDigitOffsets[2][0][0];
    g_recDigitOffsets[2][2][0]=18.0f+g_recDigitOffsets[2][1][0];
    g_recDigitOffsets[2][3][0]=18.0f+g_recDigitOffsets[2][2][0];
    g_recDigitOffsets[2][4][0]=24.0f+g_recDigitOffsets[2][3][0];
    g_recDigitOffsets[2][5][0]=18.0f+g_recDigitOffsets[2][4][0];
    g_recDigitOffsets[2][6][0]=12.0f+g_recDigitOffsets[2][5][0];
    g_recDigitOffsets[2][7][0]=16.8f+g_recDigitOffsets[2][6][0];
    g_recDigitOffsets[2][8][0]=16.8f+g_recDigitOffsets[2][7][0];
    g_recDigitOffsets[2][9][0]=16.8f+g_recDigitOffsets[2][8][0];
    g_recDigitPanelPositions[0][3].y=18.0f+g_recDigitPanelPositions[0][2].y;
    g_recDigitPanelPositions[0][4].y=18.0f+g_recDigitPanelPositions[0][3].y;
    g_recDigitPanelPositions[0][5].y=18.0f+g_recDigitPanelPositions[0][4].y;
    g_recDigitPanelPositions[0][6].y=18.0f+g_recDigitPanelPositions[0][5].y;
    g_recDigitPanelPositions[0][7].y=18.0f+g_recDigitPanelPositions[0][6].y;
    g_recDigitPanelPositions[0][8].y=18.0f+g_recDigitPanelPositions[0][7].y;
    g_recDigitPanelPositions[0][9].y=18.0f+g_recDigitPanelPositions[0][8].y;
    g_recDigitPanelPositions[1][3].y=18.0f+g_recDigitPanelPositions[1][2].y;
    g_recDigitPanelPositions[1][4].y=18.0f+g_recDigitPanelPositions[1][3].y;
    g_recDigitPanelPositions[1][5].y=18.0f+g_recDigitPanelPositions[1][4].y;
    g_recDigitPanelPositions[1][6].y=18.0f+g_recDigitPanelPositions[1][5].y;
    g_recDigitPanelPositions[1][7].y=18.0f+g_recDigitPanelPositions[1][6].y;
    g_recDigitPanelPositions[1][8].y=18.0f+g_recDigitPanelPositions[1][7].y;
    g_recDigitPanelPositions[1][9].y=18.0f+g_recDigitPanelPositions[1][8].y;
}

/* Register the digit-position initialization at startup. */
__declspec(section ".ctors") static void (*const initDigitPositions)() = RaceDigits_BuildPositions;
