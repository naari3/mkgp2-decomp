#ifndef GAME_NSWAKEUP_CLBUTTONCHECKER_H
#define GAME_NSWAKEUP_CLBUTTONCHECKER_H
#include "game/InputButtons.h"
#include "game/types/CardTextLine.h"
#include "game/types/nsWakeup.h"
extern "C" {
CardTextLine g_buttonCheckerLines[3][2] = {
    { { 212.0f, 256.0f, "係員を呼んでください", 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, "Please call an attendant", 1, 255, 255, 255, 255 } },
    { { 160.0f, 300.0f, "アイテムボタンに異常があります", 1, 255, 255, 255, 255 },
      { 204.0f, 300.0f, "Item button Error", 1, 255, 255, 255, 255 } },
    { { 130.0f, 300.0f, "対戦キャンセルボタンに異常があります", 1, 255, 255, 255, 255 },
      { 140.0f, 300.0f, "Versus Cancel button Error", 1, 255, 255, 255, 255 } }
};
}
namespace nsWakeup {
struct clButtonChecker : clInterface {
    clButtonChecker() {}
    unsigned char polling, bluePressed, redPressed, pad0B; int delay;
    virtual ~clButtonChecker();
    virtual void Init();
    virtual int Tick();
    virtual void After();
    virtual void Draw();
};
}
inline nsWakeup::clButtonChecker::~clButtonChecker() {}
inline void nsWakeup::clButtonChecker::Init() {
    polling=1; bluePressed=0; redPressed=0; delay=60;
}

inline int nsWakeup::clButtonChecker::Tick() {
    if (delay != 0) { --delay; return CHECK_BUSY; }
    if (polling) {
        clInputInterface *input = GetInputManager()->GetPlayer(0);
        if (g_backupData.panel.itemButtonBlue && input->IsHeld(INPUT_ITEM)==1) bluePressed=1;
        if (g_backupData.panel.itemButtonRed && input->IsHeld(INPUT_CANCEL)==1) redPressed=1;
        polling=0;
    }
    if (bluePressed) return CHECK_ERROR;
    if (redPressed) return CHECK_ERROR;
    return CHECK_OK;
}

inline void nsWakeup::clButtonChecker::After() {
}
inline void nsWakeup::clButtonChecker::Draw() {
    if (bluePressed) {
        DrawButtonLine(0);
        DrawButtonLine(1);
    } else if (redPressed) {
        DrawButtonLine(0);
        DrawButtonLine(2);
    }
}
extern "C" inline clInterface *clButtonChecker_New() { return new clButtonChecker; }
#endif
