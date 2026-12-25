/* clTitle, clStageSelect and clSeqEnding modes (one header each, built
 * with -sym on: each mode is its own .text, its inline virtuals are
 * generated after every create function, last mode first).
 * Nondeferred generation emits class data in reverse. */
#include "game/sprite/Sprite.h"
#include "game/singleton.h"

#include "game/types/clSceneInterface.h"

/* g_pInputState is deleted through its virtual destructor. */
struct InputStateObject {
    virtual ~InputStateObject();
};

#include "game/types/InputState.h"

#include "game/types/clJobRunner.h"
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);

extern "C" {
#include "game/MemoryManager_Alloc.h"
extern void DEMOPuts(int x, int y, int color, const char *text);
extern clSceneInterface *clCSSceneEnding_Create(int arg);
#include "game/SpriteHandle.h"
#include "game/clMenuInput.h"
extern InputState *g_pInputState;
#include "game/clGame.h"
}

static inline InputState *input_state(void)
{
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void CreateInputState(void)
{
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        *(void **)p = clMenuInput_data_803FDF28; /* the base, then the class table, as `new clMenuInput` would */
        g_pInputState = p;
        *(void **)p = clMenuInput_vtable_803FDF40; /* the base, then the class table, as `new clMenuInput` would */
        p->enabled = 0;
        p->flag5 = 1;
        p->armed = 1;
        p->notch = 0;
        p->idleTimer = 0;
        p->cooldown = 0;
        p->dir = INPUT_STEP_NONE;
        p->held = 0;
        p->edge = 0;
        p->buttons = 0;
        p->prevButtons = 0;
    }
}

#include "game/types/clTitle.h"
#include "game/types/clStageSelect.h"
#include "game/types/clSeqEnding.h"
