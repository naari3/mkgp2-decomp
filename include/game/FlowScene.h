#ifndef GAME_FLOWSCENE_H
#define GAME_FLOWSCENE_H
#include "game/types/size_t.h"

/*
 * Card / continue / result flow scene hierarchy (0x801FC1E0..0x80207324).
 *
 *   clYTaskInterface, clMnTaskInterface (game/types/clYTaskInterface.h)
 *     clMnCardT0Interface (ctor __ct__19clMnCardT0InterfaceFi, dtor __dt__19clMnCardT0InterfaceFv, vtable __vt__19clMnCardT0Interface)
 *
 * The faders carry an undefined `_key` virtual so CW never emits their
 * vtables here; the vptr stores resolve to the real lbl_* tables through
 * tools/extab_user_renames.json.
 */

extern "C++" { /* includers may wrap this header in extern "C" */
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

/* Owning pointer whose dtor deletes through the virtual dtor. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

/* The menu task bases. */
#include "game/types/clYTaskInterface.h"

/* 0x230-byte text manager (ctor __ct__11TextManagerFv, dtor TextManager_Dtor). */
#define TEXTMANAGER_EXTERN_DTOR
#include "game/types/TextManager.h"
#include "game/TexMgr.h"

extern "C" {
int isJapanese(void);
void CreditMgr_SetActiveSlot(int slot);
int CreditMgr_GetCoinCount(int slot, int mode);
}

#include "game/types/FlowSceneList.h"

/* clMnTaskManager (RTTI): the menus' task list. Seen here as a
 * FlowSceneList child; game/NamCamFlow_private.h has the
 * clYTaskManager<clMnTaskInterface> form and defines
 * FLOWSCENE_NO_TASKMANAGER. */
#ifndef FLOWSCENE_NO_TASKMANAGER
#include "game/types/clMnTaskManager.h"
#endif /* FLOWSCENE_NO_TASKMANAGER */

/* The counters: clCounterInterface and its float / int children. A unit
 * that sees another declaration of them (game/NamCamCounters.h) defines
 * FLOWSCENE_NO_COUNTERS and gets only the names here. */
#ifdef FLOWSCENE_NO_COUNTERS
class clCounterInterface;
class clFloatCounter;
class clIntCounter;
#else
#include "game/types/clCounters.h"
#endif /* FLOWSCENE_NO_COUNTERS */

/* Base of the card / continue flow scenes; ctor and the key destructor are
 * in game/clMnCardT0Interface.cpp. */
struct clMnCardT0Interface : clMnTaskInterface {
    virtual ~clMnCardT0Interface();
    std::auto_ptr<FlowSceneList> list;
    std::auto_ptr<clIntCounter> fader;
    int state;
    int subState;
    int timer;
    int cursor;
    clMnCardT0Interface(int id);
};

#include "game/types/ResCtrl.h"

#endif
