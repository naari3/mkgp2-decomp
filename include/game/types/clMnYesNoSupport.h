#ifndef GAME_CLMNYESNO_SUPPORT_H
#define GAME_CLMNYESNO_SUPPORT_H
#include "game/types/size_t.h"
#include "game/TextRenderer_Draw.h"



extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
void *operator new[](size_t size);
void operator delete[](void *p) throw();
}

#include "game/types/VObject.h"

#include "game/types/InputState.h"

extern "C" InputState *g_pInputState;

#include "game/MenuInput.h"


extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

#include "game/types/clMnTaskInterface.h"

#include "game/types/TextManager.h"

extern "C" {
#include "game/BootDispatcher.h"
int CreditMgr_GetCoinCount(bool noClamp, int player);
}


#include "game/types/FlowSceneList.h"

#include "game/types/clMnTaskManager.h"


#include "game/types/clCounters.h"

#include "game/types/ResCtrl.h"

#endif
