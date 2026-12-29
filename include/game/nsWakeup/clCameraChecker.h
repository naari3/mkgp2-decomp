#ifndef GAME_NSWAKEUP_CLCAMERACHECKER_H
#define GAME_NSWAKEUP_CLCAMERACHECKER_H

#include "game/InputButtons.h"
#include "game/types/nsWakeup.h"
extern "C" {
extern const CardTextLine g_cameraCheckerTexts[4][2] = {
    { { 212.0f, 256.0f, "係員を呼んでください", 1, 255, 255, 255, 255 },
      { 119.0f, 240.0f, "Please call an attendant", 1, 255, 255, 255, 255 } },
    { { 240.0f, 300.0f, "カメラに異常があります", 0, 255, 255, 255, 255 },
      { 260.0f, 300.0f, "CAMERA ERROR", 0, 255, 255, 255, 255 } },
    { { 200.0f, 256.0f, "カメラは使用できません", 1, 255, 255, 255, 255 },
      { 200.0f, 256.0f, "CAMERA DISABLED", 1, 255, 255, 255, 255 } },
    { { 100.0f, 360.0f, "アイテムボタンまたは対戦キャンセルボタンを押して下さい", 0, 255, 255, 255, 255 },
      { 132.0f, 360.0f, "Press Item button or Versus Cancel Button", 0, 255, 255, 255, 255 } },
};
}
namespace nsWakeup {
struct clCameraChecker : clInterface {
    int countdown; CardStep step; int result,retries,timeout;
    clCameraChecker() : countdown(3000), step(__ptmf_null), result(0) {}
    int Entry() {
        --countdown;
        if (StrPcb_GetInstance()->IsCabinetIdOutputDone() == 1 || countdown < 0) {
            step = PMF_OF_AS(CardStep, &clCameraChecker::DownloadWait);
            retries = 3;
            timeout = 300;
            NamCam_Init();
        }
        return CHECK_BUSY;
    }
    int Skip() { return CHECK_NG; }
    int DownloadWait() {
        if (timeout-- < 0) {
            step = PMF_OF_AS(CardStep, &clCameraChecker::WaitButton1000);
            result = 1;
            CameraCheckFailed_Set(1); CameraOff_Set(1);
            DebugPrintf("time out error\n"); ServiceMenuOpen_Set(1);
            return CHECK_ERROR;
        }
        char imageInfo[0x10];
        char *handle;
        if (NamCam_PollImage(&handle, 0) == 0) return CHECK_BUSY;
        timeout = 300;
        char *buffer = new char[0x4B000];
        unsigned int loaded = NamCam_LoadImage(handle, buffer, imageInfo) != 0;
        delete[] buffer;
        if (!loaded) {
            DebugPrintf("data recive error. retry %d\n",--retries);
            if (retries <= 0) {
                step = PMF_OF_AS(CardStep, &clCameraChecker::WaitButton1000);
                return CHECK_BUSY;
            }
        }
        step = PMF_OF_AS(CardStep, &clCameraChecker::Finish);
        return CHECK_OK;
    }
    int WaitButton1000() {
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_TEST) == 1) {
            result = 2;
            step = PMF_OF_AS(CardStep, &clCameraChecker::WaitButton2400);
            CameraAvailable_Set(0);
        }
        return CHECK_ERROR;
    }
    int WaitButton2400() {
        if (!GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM | INPUT_CANCEL)) return CHECK_ERROR;
        DebugPrintf("wait\n");
        result = 0;
        step = PMF_OF_AS(CardStep, &clCameraChecker::ShutdownTick);
        return CHECK_ERROR;
    }
    int ShutdownTick() {
        if (NamCam_PollEnd() == 0) return state;
        step = PMF_OF_AS(CardStep, &clCameraChecker::Finish);
        return CHECK_NG;
    }
    int Finish() { return state; }
    virtual ~clCameraChecker();
    virtual unsigned char Ready();
    virtual void Init();
    virtual int Tick();
    virtual void After();
    virtual void Draw();
};
}
inline nsWakeup::clCameraChecker::~clCameraChecker() {}
inline unsigned char nsWakeup::clCameraChecker::Ready() {
    return result != 0;
}

inline void nsWakeup::clCameraChecker::Init() {
    if (!CameraAvailable_Get())
        step = PMF_OF_AS(CardStep, &clCameraChecker::Skip);
    else {
        DebugPrintf("namcam check\n");
        step = PMF_OF_AS(CardStep, &clCameraChecker::Entry);
    }
}

inline int nsWakeup::clCameraChecker::Tick() {
    Stopwatch timer;
    timer.Start();
    int result = PMF_CALL(this, step)();
    unsigned char slow = timer.ElapsedSeconds() >= 1.0f ? 1 : 0;
    if (slow == 1) StrPcb_GetInstance()->DrainInputBuffer();
    return result;
}

inline void nsWakeup::clCameraChecker::After() {
    NamCam_End();
}

inline void nsWakeup::clCameraChecker::Draw() {
    switch (result) {
    case 1:
        DrawCameraLine(0);
        DrawCameraLine(1);
        break;
    case 2:
        DrawCameraLine(1);
        DrawCameraLine(2);
        DrawCameraLine(3);
        break;
    }
    if (Ready() == 1) CardDrawFrame();
}
extern "C" inline clInterface *CameraChecker_Alloc() {
    return new clCameraChecker;
}
#endif
