/* Its tables leave Finish/Update/Draw pure (null slots). */
#define CLYTASK_EMIT_VTABLES
#include "game/FlowScene.h"
#include "game/types/clMnTaskInterface.h"

/*
 * clMnTaskInterface ctor/dtor (0x802043EC..0x80204474): its own TU (its
 * RTTI records and names repeat those of the popup TU before it,
 * game/clMnPopup.cpp).
 */

clMnTaskInterface::~clMnTaskInterface() {}

clMnTaskInterface::clMnTaskInterface(int id_) : clYTaskInterface(id_) {}
