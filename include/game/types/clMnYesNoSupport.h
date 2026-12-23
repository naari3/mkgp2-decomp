#ifndef GAME_CLMNYESNO_SUPPORT_H
#define GAME_CLMNYESNO_SUPPORT_H
#include "game/types/size_t.h"



extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
void *operator new[](size_t size);
void operator delete[](void *p) throw();
}

#include "game/types/VObject.h"

#include "game/types/InputState.h"

extern "C" InputState *g_pInputState;

static inline InputState *GetInput() {
    return g_pInputState == 0 ? (InputState *)0 : g_pInputState;
}


extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

#include "game/types/clMnTaskInterface.h"

#define TEXTMANAGER_EXTERN_DTOR
#include "game/types/TextManager.h"

extern "C" {
int isJapanese(void);
void TexMgr_SetTexture(TextManager *tm, const char *fmt, ...);
void TexMgr_SetPos(TextManager *tm, float x, float y);
int CreditMgr_GetCoinCount(int slot, int mode);
}


#include "game/types/FlowSceneList.h"

#include "game/types/clMnTaskManager.h"


#include "game/types/clCounters.h"

#include "game/types/ResCtrl.h"

#endif
