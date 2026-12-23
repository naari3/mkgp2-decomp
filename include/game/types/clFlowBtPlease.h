#ifndef GAME_TYPES_CLFLOWBTPLEASE_H
#define GAME_TYPES_CLFLOWBTPLEASE_H

#include <list>
#include "game/types/clFlowProcess.h"

namespace nsMenuUtil { struct clMenuNode; }
namespace nsFlowBtPlease { class clPlayerPlate; }
struct clCamera;
struct LObjList;

/* The battle "please wait" flow scene (game/clFlowBtPlease.cpp): its rows
 * are kept in a std::list of menu nodes, like clFlowGpPlease's. */
typedef std::list<nsMenuUtil::clMenuNode *> RankingFlowList;
typedef RankingFlowList::iterator RankingFlowIter;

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
