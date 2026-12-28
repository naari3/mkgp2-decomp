#ifndef GAME_TYPES_NSWAKEUP_H
#define GAME_TYPES_NSWAKEUP_H

#include "game/Debug.h"
#include "game/NamCam.h"

#include "game/types/pmf.h"
#include "game/TextRenderer_Draw.h"
#include "game/StrPcbDevice.h"
#include "game/TextRendererPrivate.h"
#include "game/ServiceButtonPrivate.h"
#include "libc/stdarg.h"

namespace nsWakeup {
/* What a check's Tick returns (clInterface::state); the overlay shows
 * g_bootCheckStateNames for it: NG, CHECKING..., OK, Error, NG, NG. */
enum CheckState {
    CHECK_NOT_RUN = 0,
    CHECK_BUSY = 1,
    CHECK_OK = 2,
    CHECK_ERROR = 3,     /* shown until the operator presses a button */
    CHECK_NG = 4,        /* skipped or given up */
    CHECK_ABORT = 5      /* BootCheckManager::Tick stops the checks */
};
struct clInterface {
    virtual unsigned char Ready();
    virtual ~clInterface();
    virtual void Init();
    virtual void Draw();
    virtual int Tick() = 0;
    virtual void After();
    int state;
    clInterface() : state(0) {}
};
}
PMF_TYPE(CardStep, nsWakeup::clInterface, int, ());
/* The runtime's null member-function pointer (ptmf.c defines it as a const
 * PTMF), seen as this class's step pointer so that a step compares with it. */
extern "C" CardStep __ptmf_null;
#include "game/types/PrintState.h"
namespace nsWakeup {
struct clSteerChecker;
struct clButtonChecker;
struct clCardPrinterChecker;
struct clCameraChecker;
}
using namespace nsWakeup;
/* FlowScene.h sees the TextManager destructor out of line; this unit emits it. */
#include "game/os_time.h"
#include "game/types/Stopwatch.h"
#include "game/types/CardTextLine.h"
#include "game/types/BackupData.h"
extern "C" {
extern void *__vt__Q28nsWakeup11clInterface[], *__vt__Q28nsWakeup15clButtonChecker[];
extern CardTextLine g_steerCheckerLines[][2];
extern CardTextLine g_buttonCheckerLines[][2];
extern const CardTextLine g_cameraCheckerTexts[4][2];
extern const char *const g_printerCheckerTexts[26];
struct Sci2Card;
#include "game/Sci2Card_Status.h"
int Sci2Card_ClassifyStatusToCode();
void CardRwCheckFailed_Set(unsigned char value);
void CameraCheckFailed_Set(unsigned char value);
#include "game/BootDispatcher.h"
unsigned char Backup_HoursSinceSaveAtLeast(unsigned int threshold);
#include "game/Sci2CardRW.h"
void CardPrinterChecker_DrawStatusErrorLabel(int code);
int NamCam_PollEnd();
#include "game/types/operator_new.h"
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
int vsprintf(char *, const char *, va_list);
void TexMgr_DrawText_Format(float, float, int, int, int, int, int, const char *, ...);
void TexMgr_DrawText_Format_Variant2(int, float, float, const char *, ...);
}
static inline void CardDrawLine(const CardTextLine &line) {
    TexMgr_DrawText_Format(line.x, line.y, line.font,
        line.r, line.g, line.b, line.a, line.format);
}
static inline void DrawSteerLine(int line) {
    CardDrawLine(g_steerCheckerLines[line][isEnglishVersion()]);
}
static inline void CardDrawFrame() {
    ResCtrl rc;
    rc.mode = RESCTRL_TEV_COLOR;
    rc.width = 540.0f; rc.height = 380.0f;
    rc.Show(320.0f, 240.0f, 1.0f);
    rc.SetColor(0xFFFFFF7F);
    rc.DrawOnce(7);
}
static inline void DrawButtonLine(int line) {
    CardDrawLine(g_buttonCheckerLines[line][isEnglishVersion()]);
}
static inline void DrawCameraLine(int line) {
    CardDrawLine(g_cameraCheckerTexts[line][isEnglishVersion()]);
}
#endif

