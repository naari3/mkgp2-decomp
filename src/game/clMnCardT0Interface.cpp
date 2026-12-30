/*
 * clMnCardT0Interface, the base of the card menus (constructor and
 * destructor); clMnCardErr follows in its own file.
 */

/* Its table leaves Finish/Update/Draw pure (null slots). */
#include "game/types/clMnCardClasses.h"

clMnCardT0Interface::clMnCardT0Interface(int id) :
    clMnTaskInterface(id), list(new clMnTaskManager), fader(new clIntCounter), state(0), subState(0),
    timer(0), cursor(0) {
    fader->Set(0, 0, 1);
}

clMnCardT0Interface::~clMnCardT0Interface() {
    list->KillAll();
}
