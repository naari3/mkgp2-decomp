/* Deferred generation: definitions are in reverse target order.
 * RTTI names remain in the original replay configuration pool. */
#include "game/types/clCSPartsPlayDemo.h"
#include "game/types/RaceLimits163.h"

/* Laps, time and lap bonus of the attract-mode demo races, per cup and
 * round (clCSScenePlayDemo.cpp reads them; .data 0x80490B60). */
RaceLimits163 DEMO[8][6] = {
    {
        { 6, { 0, 0, 0 }, 120.0f, 15.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 6, { 0, 0, 0 }, 120.0f, 15.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 9, { 0, 0, 0 }, 90.0f, 15.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
    },
    {
        { 8, { 0, 0, 0 }, 120.0f, 10.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 8, { 0, 0, 0 }, 120.0f, 10.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 9, { 0, 0, 0 }, 90.0f, 10.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
        { 5, { 0, 0, 0 }, 90.0f, 30.0f },
    },
    {
        { 3, { 0, 0, 0 }, 120.0f, 40.0f },
        { 3, { 0, 0, 0 }, 120.0f, 50.0f },
        { 3, { 0, 0, 0 }, 120.0f, 40.0f },
        { 3, { 0, 0, 0 }, 120.0f, 50.0f },
        { 4, { 0, 0, 0 }, 100.0f, 40.0f },
        { 4, { 0, 0, 0 }, 100.0f, 50.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 35.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 35.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 35.0f },
    },
    {
        { 2, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 120.0f, 100.0f },
        { 2, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 120.0f, 100.0f },
        { 3, { 0, 0, 0 }, 100.0f, 90.0f },
        { 3, { 0, 0, 0 }, 100.0f, 100.0f },
    },
    {
        { 3, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 150.0f, 100.0f },
        { 3, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 150.0f, 100.0f },
        { 4, { 0, 0, 0 }, 100.0f, 90.0f },
        { 3, { 0, 0, 0 }, 150.0f, 100.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
    },
};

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
