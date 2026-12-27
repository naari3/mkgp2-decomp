#ifndef GAME_TYPES_NSWAKEUP_H
#define GAME_TYPES_NSWAKEUP_H
#include "game/types/pmf.h"
#include "game/TextRenderer_Draw.h"
#include "game/StrPcbDevice.h"
#include "game/TextDraw801F.h"
#include "game/ServiceButtonPrivate.h"
#include "libc/stdarg.h"

namespace nsWakeup {
/* What a check's Tick returns (clInterface::state); the overlay shows
 * g_cardTaskStateNames for it: NG, CHECKING..., OK, Error, NG, NG. */
enum CheckState {
    CHECK_NOT_RUN = 0,
    CHECK_BUSY = 1,
    CHECK_OK = 2,
    CHECK_ERROR = 3,     /* shown until the operator presses a button */
    CHECK_NG = 4,        /* skipped or given up */
    CHECK_ABORT = 5      /* CardTaskManager::Tick stops the checks */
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
extern "C" CardStep __ptmf_null;
#include "game/types/PrintState.h"
namespace nsWakeup {
struct clSteerChecker;
struct clButtonChecker;
struct clCardPrinterChecker;
struct clCameraChecker;
}
using namespace nsWakeup;
typedef clInterface CardTaskObject;
typedef clSteerChecker WelcomeObject;
typedef clButtonChecker WaitInputObject;
typedef clCardPrinterChecker PrintObject;
typedef clCameraChecker CameraObject;
/* FlowScene.h sees the TextManager destructor out of line; this unit emits it. */
struct CardFrameTimer {
    unsigned int started;
    CardFrameTimer() {}
    ~CardFrameTimer() {}
};
#include "game/types/CardTextLine.h"
#include "game/types/BackupData.h"
extern "C" {
extern void *__vt__Q28nsWakeup11clInterface[], *__vt__Q28nsWakeup15clButtonChecker[];
extern CardTextLine g_steerCheckerLines[][2];
extern CardTextLine g_buttonCheckerLines[][2];
extern const CardTextLine g_cameraCheckerTexts[8];
extern const char *const g_printerCheckerTexts[26];
extern const char kMsgChecking[];
extern const char  g_cameraCheckTimeoutMsg[], g_cameraCheckRetryMsg[], g_printerFontTransferMsg[], g_printerJobMsgs[];
extern const char g_printerCheckerMsgs[], g_printerCleaningMsg[], g_printerCleaningErrorMsg[], g_printerExecModeErrorMsg[], lbl_80312F5C[];
extern const char lbl_80312F8C[], lbl_80312FA0[];
void DebugPrintf(const char *, ...);
struct Sci2Card;
#include "game/Sci2Card_Status.h"
int Sci2Card_ClassifyStatusToCode();
unsigned char Sci2Card_IsCardInReader();
unsigned char Sci2Card_BeginSpace();
unsigned char Sci2Card_WaitPingStatus();
void CardRwCheckFailed_Set(unsigned char value);
void CameraCheckFailed_Set(unsigned char value);
#include "game/BootDispatcher.h"
void CameraAvailable_Set(unsigned char enable);
void ServiceMenuOpen_Set(unsigned char value);
unsigned char CardRwAvailable_Get();
unsigned char CameraAvailable_Get();
unsigned char Backup_HoursSinceSaveAtLeast(unsigned int threshold);
#include "game/Sci2CardRW.h"
void CardPrinterChecker_DrawStatusErrorLabel(int code);
int NamCam_Init();
int NamCam_End(void);
int NamCam_PollImage(char **outData, unsigned int *outSize);
int NamCam_LoadImage(void *imageData, void *dst, void *info);
int NamCam_PollEnd();
#include "game/MemoryManager_Alloc.h"
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
int vsprintf(char *, const char *, va_list);
void TexMgr_DrawText_Format(float, float, int, int, int, int, int, const char *, ...);
void TexMgr_DrawText_Format_Variant2(int, float, float, const char *, ...);
}
static inline void CardDrawLine(CardTextLine *line) {
    TexMgr_DrawText_Format(line->x, line->y, line->font,
        line->r, line->g, line->b, line->a, line->format);
}
static inline void CardDrawWelcome(unsigned int offset) {
    CardDrawLine((CardTextLine *)((unsigned char *)g_steerCheckerLines + offset) + isEnglishVersion());
}
static inline void CardDrawFrame() {
    ResCtrl rc;
    rc.mode = 2;
    rc.width = 540.0f; rc.height = 380.0f;
    rc.Show(320.0f, 240.0f, 1.0f);
    rc.SetColor(0xFFFFFF7F);
    rc.DrawOnce(7);
}
#define CardMicroseconds(ticks) (((ticks) * 8) / ((*(unsigned int *)0x800000F8 / 4) / 125000))
static inline void CardDrawWait(unsigned int offset) {
    CardDrawLine((CardTextLine *)((unsigned char *)g_buttonCheckerLines + offset) + isEnglishVersion());
}
static inline void CardDrawCamera(unsigned int offset) {
    CardDrawLine((CardTextLine *)((unsigned char *)g_cameraCheckerTexts + offset) + isEnglishVersion());
}
#endif

