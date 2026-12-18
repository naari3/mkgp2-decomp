#ifndef GAME_TYPES_CLMNTASKMANAGERY_H
#define GAME_TYPES_CLMNTASKMANAGERY_H

/* clMnTaskManager as declared: a clYTaskManager of menu tasks. Its key
 * function and table are in game/clMnPopup.cpp, the destructor in
 * game/NamCamFlow.cpp. Units without the MSL list use the FlowSceneList
 * view in types/clMnTaskManager.h instead. */
#include "game/types/clYTaskManager.h"

class clMnTaskManager : public clYTaskManager<clMnTaskInterface> {
public:
    clMnTaskManager() {}
    virtual void Update();
    virtual void Draw();
    virtual ~clMnTaskManager();
    void Sort();
    void Kill(unsigned int id);
};

#endif /* GAME_TYPES_CLMNTASKMANAGERY_H */
