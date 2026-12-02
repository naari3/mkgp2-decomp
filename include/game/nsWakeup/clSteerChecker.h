#ifndef GAME_NSWAKEUP_CLSTEERCHECKER_H
#define GAME_NSWAKEUP_CLSTEERCHECKER_H
extern "C" {
CardTextLine CardTaskChecks_data_803FE480[5][2] = {
    { { 232.0f, 300.0f, (const char *)data_803FE480_rodata_80312874, 1, 255, 255, 255, 255 },
      { 212.0f, 300.0f, (const char *)lbl_80312884, 1, 255, 255, 255, 255 } },
    { { 144.0f, 348.0f, (const char *)data_803FE480_rodata_80312894, 1, 255, 0, 0, 255 },
      { 184.0f, 348.0f, (const char *)lbl_803128B8, 1, 255, 0, 0, 255 } },
    { { 212.0f, 256.0f, (const char *)CardTaskManager_RenderOverlay_rodata_803128CC, 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, (const char *)lbl_803128E4, 1, 255, 255, 255, 255 } },
    { { 188.0f, 325.0f, (const char *)data_803FE480_rodata_80312900, 1, 255, 255, 255, 255 },
      { 232.0f, 332.0f, (const char *)lbl_8031291C, 1, 255, 255, 255, 255 } },
    { { 208.0f, 332.0f, (const char *)lbl_80312928, 1, 255, 255, 255, 255 },
      { 208.0f, 332.0f, (const char *)lbl_80312928, 1, 255, 255, 255, 255 } }
};
}
extern "C" void CardTaskWelcome_DrawStatus(WelcomeObject *) {
    CardDrawWelcome(0x80);
    void *pcb = StrPcb_GetInstance();
    if (!StrPcb_GetCommErrorFlag(pcb)) {
        CardDrawWelcome(0xC0);
        const char *error = StrPcb_GetErrorCodeString(pcb);
        TexMgr_DrawText_Format_Variant2(0, 308.0f, 296.0f, lbl_806D3338,
            error[0], error[1], error[2]);
    } else CardDrawWelcome(0x100);
    CardDrawFrame();
}
namespace nsWakeup {
struct clSteerChecker : clInterface {
    CardStep step; int result, counter;
    clSteerChecker() : step(lbl_803F1C68), result(0) {}
    int StepStatus() {
        WelcomeObject *self=this;
        switch (int status = StrPcb_TimerTick(StrPcb_GetInstance())) {
        case 0: return 1;
        case 1: self->step = PMF_OF_AS(CardStep, &clSteerChecker::StepCommCheck); self->result = 0; return 2;
        case 2: self->step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); self->result = 2; return 3;
        default:
            DebugPrintf(lbl_80312F14, status);
            self->step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); self->result = 3; return 3;
        }
    }
    int StepCommCheck() {
        WelcomeObject *self=this;
        void *pcb = StrPcb_GetInstance();
        StrPcb_GetErrorCodeString(pcb);
        if (StrPcb_HasError(pcb) == 1 || StrPcb_GetCommErrorFlag(pcb) == 1) {
            self->step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); self->result = 2; return 3;
        }
        return 2;
    }
    int StepInputCheck() {
        InputMgr_GetPlayer(GetInputManager(), 0);
        return 3;
    }
    virtual ~clSteerChecker();
    virtual unsigned char Ready();
    virtual void Init();
    virtual int Tick();
    virtual void After();
    virtual void Draw();
};
}
inline nsWakeup::clSteerChecker::~clSteerChecker() {}
inline unsigned char nsWakeup::clSteerChecker::Ready() {
    WelcomeObject *self=this;

    if (self->result == 2 || self->result == 3) return 1;
    return 0;
}
inline void nsWakeup::clSteerChecker::Init() {
    WelcomeObject *self=this;

    self->state = 1; self->step = PMF_OF_AS(CardStep, &clSteerChecker::StepStatus);
    self->result = 1; self->counter = 0;
    StrPcb_BeginTimedNeutral(StrPcb_GetInstance());
}
inline int nsWakeup::clSteerChecker::Tick() {
    WelcomeObject *self=this;

    ++self->counter;
    return PMF_CALL(self, self->step)();
}
inline void nsWakeup::clSteerChecker::After() {
}
inline void nsWakeup::clSteerChecker::Draw() {
    WelcomeObject *self=this;

    switch (self->result) {
    case 1:
        if ((self->counter & 31) < 24) CardDrawWelcome(0x40);
        break;
    case 2:
        CardDrawWelcome(0x80);
        {
            void *pcb = StrPcb_GetInstance();
            if (!StrPcb_GetCommErrorFlag(pcb)) {
                CardDrawWelcome(0xC0);
                const char *error = StrPcb_GetErrorCodeString(pcb);
                TexMgr_DrawText_Format_Variant2(0,308.0f,296.0f,lbl_806D3338,
                    error[0],error[1],error[2]);
            } else CardDrawWelcome(0x100);
            CardDrawFrame();
        }
        break;
    case 3: CardDrawWelcome(0); break;
    }
    if (self->result != 1) {
        ResCtrl rc;
        rc.mode=2;
        rc.width=540.0f; rc.height=380.0f;
        rc.Show(320.0f,240.0f,1.0f);
        rc.SetColor(0xFFFFFF7F);
        SpriteHandle_DrawOnce(&rc,7);
    }
}
extern "C" inline clInterface *CardTaskWelcome_New() { return new WelcomeObject; }
#endif
