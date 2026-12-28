#ifndef GAME_TYPES_CLFLOWBTPLEASE_H
#define GAME_TYPES_CLFLOWBTPLEASE_H

#include "game/types/clFlowProcess.h"

#include <list>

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
    enum Phase {
        PHASE_WAIT_SYNC = 0,  /* until every linked cabinet reaches this step */
        PHASE_FADE_OUT = 1    /* the fade, then FLOW_FINISHED after 30 frames */
    };
    unsigned char phase;

    int WaitSync();
};

#endif
