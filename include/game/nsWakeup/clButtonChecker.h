#ifndef GAME_NSWAKEUP_CLBUTTONCHECKER_H
#define GAME_NSWAKEUP_CLBUTTONCHECKER_H
extern "C" {
CardTextLine CardTaskWaitInput_DrawByButtons_data_803FE5FC[3][2] = {
    { { 212.0f, 256.0f, (const char *)kMsgCallAttendantJa, 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, (const char *)kMsgCallAttendant, 1, 255, 255, 255, 255 } },
    { { 160.0f, 300.0f, (const char *)kMsgItemButtonErrorJa, 1, 255, 255, 255, 255 },
      { 204.0f, 300.0f, (const char *)kMsgItemButtonError, 1, 255, 255, 255, 255 } },
    { { 130.0f, 300.0f, (const char *)kMsgVsCancelButtonErrorJa, 1, 255, 255, 255, 255 },
      { 140.0f, 300.0f, (const char *)kMsgVsCancelButtonError, 1, 255, 255, 255, 255 } }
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
    WaitInputObject *self=this;

    self->polling=1; self->bluePressed=0; self->redPressed=0; self->delay=60;
}
inline int nsWakeup::clButtonChecker::Tick() {
    WaitInputObject *self=this;

    if (self->delay != 0) { --self->delay; return 1; }
    if (self->polling) {
        clInputInterface *input = InputMgr_GetPlayer(GetInputManager(),0);
        if (g_backupData.itemButtonBlue && input->IsHeld(0x2000)==1) self->bluePressed=1;
        if (g_backupData.itemButtonRed && input->IsHeld(0x400)==1) self->redPressed=1;
        self->polling=0;
    }
    if (self->bluePressed) return 3;
    return (self->redPressed != 0) + 2;
}
inline void nsWakeup::clButtonChecker::After() {
}
inline void nsWakeup::clButtonChecker::Draw() {
    WaitInputObject *self=this;

    if (self->bluePressed) {
        CardDrawWait(0x0);
        CardDrawWait(0x40);
    } else if (self->redPressed) {
        CardDrawWait(0x0);
        CardDrawWait(0x80);
    }
}
extern "C" inline clInterface *CardTaskWaitInput_New() { return new WaitInputObject; }
#endif
