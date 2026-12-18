#ifndef GAME_TYPES_CLFLOWBTPLEASE_H
#define GAME_TYPES_CLFLOWBTPLEASE_H

#include "game/types/clFlowProcess.h"

namespace nsMenuUtil { struct clMenuNode; }
namespace nsFlowBtPlease { class clPlayerPlate; }
struct clCamera;
struct LObjList;

/* The battle "please wait" flow scene (game/clFlowBtPlease.cpp): its rows
 * are kept in a std::list-shaped list of menu nodes. */
struct RankingFlowNode {
    RankingFlowNode *prev, *next;
    nsMenuUtil::clMenuNode *entry;
};
struct RankingFlowIter {
    RankingFlowNode *node;
    RankingFlowIter() {}
    RankingFlowIter(RankingFlowNode *n) : node(n) {}
    RankingFlowIter(const RankingFlowIter &it) : node(it.node) {}
};
struct RankingFlowList;
extern "C" {
RankingFlowIter DoublyLinkedList_PushBefore(RankingFlowList *, const RankingFlowIter *, nsMenuUtil::clMenuNode *const *);
RankingFlowIter DoublyLinkedList_EraseRange(RankingFlowList *, const RankingFlowIter &, const RankingFlowIter &);
}
struct RankingFlowList {
    int count;
    RankingFlowNode *last, *first;
    RankingFlowList();
    ~RankingFlowList() {
        if (this) {
            if (this) {
                RankingFlowNode *end = End();
                DoublyLinkedList_EraseRange(this, RankingFlowIter(end->next), RankingFlowIter(end));
            }
        }
    }
    RankingFlowNode *End() { return (RankingFlowNode *)&last; }
};

class clFlowBtPlease : public clFlowProcess {
public:
    clFlowBtPlease();
    virtual ~clFlowBtPlease();
    virtual int Update();
    virtual void Draw();
    int state;
    RankingFlowList list;
    nsFlowBtPlease::clPlayerPlate *players[4];
    clCamera *world;
    LObjList *lights;
    int count, delay, timer;
    unsigned char phase;
};

#endif
