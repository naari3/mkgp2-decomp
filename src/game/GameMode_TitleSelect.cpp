/* clTitle, clStageSelect and clSeqEnding modes (one header each, built
 * with -sym on: each mode is its own .text, its inline virtuals are
 * generated after every create function, last mode first).
 * Nondeferred generation emits class data in reverse. */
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
extern void *Alloc(unsigned long size);
extern void DEMOPuts(int x, int y, int color, const char *text);
extern clSceneInterface *clCSSceneEnding_Create(int arg);
extern void SprSlot_ClearAll(void);
extern void SpriteHandle_DrawAllLayersThunk2(void);
extern char lbl_80328DC8[];
extern char lbl_80328DB8[];
extern void *lbl_803FDF28[];
extern void *lbl_803FDF40[];
extern InputState *g_pInputState;
extern int g_characterId;
}

static inline InputState *input_state(void)
{
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void CreateInputState(void)
{
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        p->vtable = lbl_803FDF28;
        g_pInputState = p;
        p->vtable = lbl_803FDF40;
        p->enabled = 0;
        p->flag5 = 1;
        p->flag6 = 1;
        p->words08[0] = 0;
        p->words08[1] = 0;
        p->words08[2] = 0;
        p->dir = 0;
        p->held = 0;
        p->edge = 0;
        p->words20[0] = 0;
        p->words20[1] = 0;
    }
}

#include "game/types/clTitle.h"
#include "game/types/clStageSelect.h"
#include "game/types/clSeqEnding.h"
