/*
 * clMnCardT0Interface base and the card-eject result task @ 0x801FD320..0x801FD924.
 */

/* Its table leaves Finish/Update/Draw pure (null slots). */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
}

#include "game/types/CardEjectTask.h"

clMnCardT0Interface::~clMnCardT0Interface() {
    MnTaskManager_KillAll(list.p);
}

clMnCardT0Interface::clMnCardT0Interface(int id)
    : clMnTaskInterface(id), list(new SceneListImpl), fader(new clIntCounter), state(0), subState(0),
      timer(0), cursor(0) {
    TweenI_Set(fader.p, 0, 0, 1);
}

