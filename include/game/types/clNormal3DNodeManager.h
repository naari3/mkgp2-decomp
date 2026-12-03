#ifndef GAME_TYPES_CLNORMAL3DNODEMANAGER_H
#define GAME_TYPES_CLNORMAL3DNODEMANAGER_H

#include "game/types/clNodeManager.h"

struct clNormal3D;
class ModelHandle;
class cLNormal3DWrap_Slot;

/* The shared model pool (g_normal3DWrapMgr, 0x24 bytes): archive name ->
 * clNormal3D, plus the slot pool that cLNormal3DWrap_Mgr_AcquireSlot /
 * _ReleaseSlot hand out (src/game/cLNormal3DWrap.cpp). */
class clNormal3DNodeManager : public clNodeManager<char *, clNormal3D *> {
public:
    clNormal3DNodeManager();
    virtual ~clNormal3DNodeManager();

    inline cLNormal3DWrap_Slot *PopFreeSlot()
    {
        if (m_freeCount <= 0) {
            return 0;
        }
        m_freeCount--;
        return m_freeList[m_freeCount];
    }

    ModelHandle **m_handles;
    cLNormal3DWrap_Slot *m_slots;
    cLNormal3DWrap_Slot **m_freeList;
    int m_freeCount;
};

#endif /* GAME_TYPES_CLNORMAL3DNODEMANAGER_H */
