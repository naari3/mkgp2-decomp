/* Deferred generation: definitions are in reverse target order.
 * RTTI names remain in the original replay configuration pool. */
#include "game/types/clCSPartsPlayDemo.h"

extern "C" clCSPartsPlayDemo *clCSPartsPlayDemo_Create(void *desc) {
    return new clCSPartsPlayDemo(desc);
}
void clCSPartsPlayDemo::Release() { delete this; }
unsigned char clCSPartsPlayDemo::IsDone() { return done; }
clCSPartsPlayDemo::~clCSPartsPlayDemo() {
    if (loader) delete loader;
}
void clCSPartsPlayDemo::Update() {
    if (!done && loader) {
        if (DemoRace_Tick(loader) == 1) done = 1;
    }
}
void clCSPartsPlayDemo::Draw() {
    if (!done && loader) DemoRace_Draw(loader);
}
