#ifndef GAME_NSWAKEUP_CLBUTTONCHECKER_H
#define GAME_NSWAKEUP_CLBUTTONCHECKER_H
extern "C" {
CardTextLine CardTaskWaitInput_DrawByButtons_data_803FE5FC[3][2] = {
    { { 212.0f, 256.0f, (const char *)CardTaskManager_RenderOverlay_rodata_803128CC, 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, (const char *)lbl_803128E4, 1, 255, 255, 255, 255 } },
    { { 160.0f, 300.0f, (const char *)data_803FE480_rodata_80312938, 1, 255, 255, 255, 255 },
      { 204.0f, 300.0f, (const char *)lbl_80312958, 1, 255, 255, 255, 255 } },
    { { 130.0f, 300.0f, (const char *)data_803FE480_rodata_8031296C, 1, 255, 255, 255, 255 },
      { 140.0f, 300.0f, (const char *)lbl_80312994, 1, 255, 255, 255, 255 } }
};
}
namespace nsWakeup {
struct clButtonChecker : clInterface {
    clButtonChecker() {}
    unsigned char polling, button2000, button400, pad0B; int delay;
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

    self->polling=1; self->button2000=0; self->button400=0; self->delay=60;
}
inline int nsWakeup::clButtonChecker::Tick() {
    WaitInputObject *self=this;

    if (self->delay != 0) { --self->delay; return 1; }
    if (self->polling) {
        clInputInterface *input = InputMgr_GetPlayer(GetInputManager(),0);
        if (g_backupData.itemButton2000 && input->IsHeld(0x2000)==1) self->button2000=1;
        if (g_backupData.itemButton400 && input->IsHeld(0x400)==1) self->button400=1;
        self->polling=0;
    }
    if (self->button2000) return 3;
    return (self->button400 != 0) + 2;
}
inline void nsWakeup::clButtonChecker::After() {
}
inline void nsWakeup::clButtonChecker::Draw() {
    WaitInputObject *self=this;

    if (self->button2000) {
        CardDrawWait(0x0);
        CardDrawWait(0x40);
    } else if (self->button400) {
        CardDrawWait(0x0);
        CardDrawWait(0x80);
    }
}
extern "C" inline clInterface *CardTaskWaitInput_New() { return new WaitInputObject; }
#endif
