/* Deferred generation: definitions are in reverse target order.
 * RTTI names remain in the original replay configuration pool. */
#include "game/types/clCSPartsPlayDemo.h"
extern "C" void DemoRace_Draw(void *);
extern "C" unsigned char DemoRace_Tick(void *);
extern "C" void DemoRace_Destroy(void *, int);

extern "C" clCSPartsPlayDemo *clCSPartsPlayDemo_Create(void *desc) {
    return new clCSPartsPlayDemo(desc);
}
void clCSPartsPlayDemo::Destroy() { delete this; }
unsigned char clCSPartsPlayDemo::Done() { return done; }
clCSPartsPlayDemo::~clCSPartsPlayDemo() {
    if (loader) DemoRace_Destroy(loader, 1);
}
void clCSPartsPlayDemo::Update() {
    if (!done && loader) {
        if (DemoRace_Tick(loader) == 1) done = 1;
    }
}
void clCSPartsPlayDemo::Draw() {
    if (!done && loader) DemoRace_Draw(loader);
}
