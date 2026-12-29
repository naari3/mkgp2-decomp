/* clMnSetting and clMnCardInfo: original deferred card-settings unit. */
#include "game/types/size_t.h"
#include "game/types/clMenuInput.h"
#include "game/types/operator_new.h"
#include "game/clYokome.h"
#include "game/types/clMnSetting.h"
#include "game/clMnSetting.h"
#include "game/BootDispatcher.h"
#include "game/CupRoundTable.h"
#include "game/types/teSingleton.h"
#include "libc/wchar.h"
typedef unsigned char u8;
extern "C" { clMnSetting *g_mnSetting; }

/* The menu's timing and layout settings, read by the card menu pages, the
 * name camera, the result screen and the prompt pair. They are objects with
 * a value no other file sees (clMnCardT02.cpp copies one at start-up),
 * and their .sdata2 block follows MnCardSys.cpp's and precedes
 * clMnBackTask.cpp's. ASSUMED: this file defines them; by link order
 * UISeHelpers.cpp, clFloatCntSchedule.cpp or the head of clMnBackTask.cpp
 * could as well. */
/* Fade length of the card menus (clMnCardT01, clMnCardT02, clRsCard). */
extern const int g_mnFadeFrames = 120;
/* The name camera's timers (clEzNamCam2.cpp), in frames: the menu's time
 * (the short one without a camera or with the camera off),
 * the time from which the button ends the capture and its hint lines show,
 * and the review time after the flash. */
extern const int g_namCamMenuTime = 600;
extern const int g_namCamMenuTimeShort = 120;
extern const int g_namCamSkipTime = 600;
extern const int g_namCamReviewTime = 120;
/* Start of the continue / next race countdowns. */
extern const int g_countdownFrames = 1200;
/* Buttons that skip or close the card menu pages (0x2000 and INPUT_ACCEL). */
extern const int g_mnProceedButtons[2] = { 0x2100, 0 };
/* Where the handle and pedal prompts sit (MnPromptPair.cpp, clCSPartsChallenge.cpp). */
extern const float g_handlePromptX = 89.0f;
extern const float g_handlePromptY = 458.0f;
extern const float g_pedalPromptX = 315.0f;
extern const float g_pedalPromptY = 457.0f;
/* The input is not read: the direction comes from the shared input state. */
extern "C" int MenuInput_GetDir(clInputInterface *input) {
    return teSingleton<clMenuInput>::GetInstance()->dir;
}
/* Clears the card info and sets its default flags, six entries each (what
 * the arrays a1..f4 hold is not known); with the card reader on, entry 5
 * of a1..a4 is 0 and only column 0 of c1..c4 is set. */
void clMnCardInfo::Init() {
    int i;
    checkCount = 0;
    x8 = 0;
    xc = 0;
    for (i = 0; i < 6; i++) {
        a1[i] = 0;
        b1[i] = 0;
        a2[i] = 0;
        b2[i] = 0;
        a3[i] = 0;
        b3[i] = 0;
        a4[i] = 0;
        b4[i] = 0;
        for (int j = 0; j < 4; j++) {
            c1[i][j] = 0;
            d1[i][j] = 0;
            c2[i][j] = 0;
            d2[i][j] = 0;
            c3[i][j] = 0;
            d3[i][j] = 0;
            c4[i][j] = 0;
            d4[i][j] = 0;
        }
        for (int j = 0; j < 4; j++) {
            f1[i][j] = 0;
            f4[i][j] = 0;
        }
    }
    for (int k = 0; k < 6; k++) {
        i = k;
        a1[i] = 1;
        a2[i] = 1;
        a3[i] = 1;
        a4[i] = 1;
        if (CardRwAvailable_Get() && !CardRwOff_Get()) {
            c1[i][0] = 1;
            c2[i][0] = 1;
            c3[i][0] = 1;
            c4[i][0] = 1;
        } else {
            c1[i][0] = 1;
            c1[i][1] = 1;
            c2[i][0] = 1;
            c2[i][1] = 1;
            c3[i][0] = 1;
            c3[i][1] = 1;
            c4[i][0] = 1;
            c4[i][1] = 1;
        }
    }
    for (i = 0; i < 6; i++) {
        e1[i] = 1;
        for (int j = 0; j < 4; j++) {
            f1[i][j] = 1;
        }
    }
    if (CardRwAvailable_Get() && !CardRwOff_Get()) {
        a1[5] = 0;
        a2[5] = 0;
        a3[5] = 0;
        a4[5] = 0;
    }
    for (i = 0; i < 6; i++) {
        x134[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        name[i] = 0;
    }
    chara = 0;
}
void clMnCardInfo::IncCardCheckCount() {
    int prev = checkCount;
    checkCount = prev + 1;
    DebugPrintf("clMnCardInfo::incCardCheckCount() %d->%d\n", prev, checkCount);
}
void clMnCardInfo::Reset() {}
void clMnCardInfo::CopyName(void *dst) { wcsncpy((unsigned short *)dst, (const unsigned short *)name, 5); }
clMnSetting::~clMnSetting() {
    JobRunner_Destroy();
    CupRoundTable::Destroy();
    DebugPrintf("clMnSetting _dt\n");
}
extern "C" clMnSetting *clMnSetting_GetInstance(void) {
    if (g_mnSetting == 0) {
        g_mnSetting = new clMnSetting;
    }
    return g_mnSetting;
}

extern "C" void clMnSetting_Destroy(void) {
    if (g_mnSetting) {
        delete g_mnSetting;
        g_mnSetting = 0;
    }
}

void clMnSetting::SetCup(int value) { cup = value; }
