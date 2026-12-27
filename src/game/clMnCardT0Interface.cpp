/*
 * clMnCardT0Interface, the base of the card menus (constructor and
 * destructor), @ 0x801FD32C..0x801FD500; clMnCardErr follows in its own file.
 */

/* Its table leaves Finish/Update/Draw pure (null slots). */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"
#include "game/types/FlowController.h"

clMnCardT0Interface::~clMnCardT0Interface() { list->KillAll(); }

clMnCardT0Interface::clMnCardT0Interface(int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), fader(new clIntCounter), state(0), subState(0), timer(0),
      cursor(0) {
    fader->Set(0, 0, 1);
}
