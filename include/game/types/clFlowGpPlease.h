#ifndef GAME_TYPES_CLFLOWGPPLEASE_H
#define GAME_TYPES_CLFLOWGPPLEASE_H

#include "game/types/clFlowProcess.h"

#include <list>

namespace nsMenuUtil { struct clMenuNode; }

/* The grand prix "next race" flow scene (game/clFlowGpPlease.cpp): its rows
 * are kept in a std::list of menu nodes, like clFlowBtPlease's. */
typedef std::list<nsMenuUtil::clMenuNode *> GpNodeList;

class clFlowGpPlease : public clFlowProcess {
public:
    clFlowGpPlease();
    virtual ~clFlowGpPlease();
    virtual int Update();
    virtual void Draw();
    int Poll();
    GpNodeList list;
    int timer;
    unsigned char active;
    int next;
};

#endif /* GAME_TYPES_CLFLOWGPPLEASE_H */
