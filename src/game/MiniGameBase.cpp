/* clCGame: the mini-game base class (coin challenges, rival run, ...).
 * Its destructor is the key function, so this unit emits the base list,
 * the vtable and the RTTI records. Update/Draw live in ZoneList.c. */
#include "game/types/clJobRunner.h"
void operator delete(void*);
extern "C" {
void HSD_FObjForceLinearInterp(int);
void fn_801DE6E8();
void SetCourseScene3D(void*);
}
struct clCGame : clJobRunner {
    float x4;
    virtual ~clCGame();
    virtual int Update();
    virtual void Draw();
};
clCGame::~clCGame() {
    HSD_FObjForceLinearInterp(0);
    fn_801DE6E8();
    SetCourseScene3D(0);
}
