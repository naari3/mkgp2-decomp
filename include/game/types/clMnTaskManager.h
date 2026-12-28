#ifndef GAME_TYPES_CLMNTASKMANAGER_H
#define GAME_TYPES_CLMNTASKMANAGER_H

/* clMnTaskManager: a clYTaskManager of menu tasks. Its key function and
 * table are in game/clMnTaskInterface.cpp; the destructor is generated in
 * game/clEzNamCam2.cpp. */
#include "game/types/clYTaskInterface.h"
#include "game/types/clYTaskManager.h"

class clMnTaskManager : public clYTaskManager<clMnTaskInterface> {
public:
    clMnTaskManager() {}
    virtual void Update();
    virtual void Draw();
    virtual ~clMnTaskManager();
    void Sort();
    void Kill(unsigned int id);
    void AddCountdown(int id, int number);
    clMnTaskInterface *FindTask(int id);
    void InsertTask(clMnTaskInterface *task, int mode);
    void AddInitialTask();
    void SpawnSpark(int id, int layer, float x, float y, unsigned char toRight);
};

#endif /* GAME_TYPES_CLMNTASKMANAGER_H */
