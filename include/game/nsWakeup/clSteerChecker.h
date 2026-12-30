#ifndef GAME_NSWAKEUP_CLSTEERCHECKER_H
#define GAME_NSWAKEUP_CLSTEERCHECKER_H

#include "game/types/CardTextLine.h"
#include "game/types/nsWakeup.h"
CardTextLine g_steerCheckerLines[5][2] = {
    { { 232.0f, 300.0f, "予想しない例外", 1, 255, 255, 255, 255 },
      { 212.0f, 300.0f, "Program error", 1, 255, 255, 255, 255 } },
    { { 144.0f, 348.0f, "ハンドルに手を触れないでください", 1, 255, 0, 0, 255 },
      { 184.0f, 348.0f, "Do not touch wheel", 1, 255, 0, 0, 255 } },
    { { 212.0f, 256.0f, "係員を呼んでください", 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, "Please call an attendant", 1, 255, 255, 255, 255 } },
    { { 188.0f, 325.0f, "ハンドルに異常があります", 1, 255, 255, 255, 255 },
      { 232.0f, 332.0f, "Wheel error", 1, 255, 255, 255, 255 } },
    { { 208.0f, 332.0f, "JVS I/O ERROR", 1, 255, 255, 255, 255 },
      { 208.0f, 332.0f, "JVS I/O ERROR", 1, 255, 255, 255, 255 } }
};
void StrPcb_DrawErrorScreen(void) {
    DrawSteerLine(2);
    StrPcb *pcb = StrPcb_GetInstance();
    if (!pcb->GetCommErrorFlag()) {
        DrawSteerLine(3);
        const char *error = pcb->GetErrorCodeString();
        TexMgr_DrawText_Format_Variant2(0, 308.0f, 296.0f, "%c%c%c",
            error[0], error[1], error[2]);
    } else DrawSteerLine(4);
    CardDrawFrame();
}
namespace nsWakeup {
struct clSteerChecker : clInterface {
    CardStep step; int result, counter;
    clSteerChecker() : step(__ptmf_null), result(0) {}
    int StepStatus() {
        switch (int status = StrPcb_GetInstance()->TimerTick()) {
        case STRPCB_TICK_WAIT: return CHECK_BUSY;
        case STRPCB_TICK_READY: step = PMF_OF_AS(CardStep, &clSteerChecker::StepCommCheck); result = 0; return CHECK_OK;
        case STRPCB_TICK_ERROR: step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); result = 2; return CHECK_ERROR;
        default:
            DebugPrintf("error exec mode %d\n", status);
            step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); result = 3; return CHECK_ERROR;
        }
    }
    int StepCommCheck() {
        StrPcb *pcb = StrPcb_GetInstance();
        pcb->GetErrorCodeString();
        if (pcb->HasError() == 1 || pcb->GetCommErrorFlag() == 1) {
            step = PMF_OF_AS(CardStep, &clSteerChecker::StepInputCheck); result = 2; return CHECK_ERROR;
        }
        return CHECK_OK;
    }
    int StepInputCheck() {
        GetInputManager()->GetPlayer(0);
        return CHECK_ERROR;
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
    if (result == 2 || result == 3) return 1;
    return 0;
}

inline void nsWakeup::clSteerChecker::Init() {
    state = 1; step = PMF_OF_AS(CardStep, &clSteerChecker::StepStatus);
    result = 1; counter = 0;
    StrPcb_GetInstance()->BeginTimedNeutral();
}

inline int nsWakeup::clSteerChecker::Tick() {
    ++counter;
    return PMF_CALL(this, step)();
}

inline void nsWakeup::clSteerChecker::After() {
}
inline void nsWakeup::clSteerChecker::Draw() {
    switch (result) {
    case 1:
        if ((counter & 31) < 24) DrawSteerLine(1);
        break;
    case 2:
        DrawSteerLine(2);
        {
            StrPcb *pcb = StrPcb_GetInstance();
            if (!pcb->GetCommErrorFlag()) {
                DrawSteerLine(3);
                const char *error = pcb->GetErrorCodeString();
                TexMgr_DrawText_Format_Variant2(0,308.0f,296.0f,"%c%c%c",
                    error[0],error[1],error[2]);
            } else DrawSteerLine(4);
            CardDrawFrame();
        }
        break;
    case 3: DrawSteerLine(0); break;
    }
    if (result != 1) {
        ResCtrl rc;
        rc.mode=2;
        rc.width=540.0f; rc.height=380.0f;
        rc.Show(320.0f,240.0f);
        rc.SetColor(0xFFFFFF7F);
        rc.DrawOnce(7);
    }
}
inline clInterface *clSteerChecker_New() { return new clSteerChecker; }
#endif
