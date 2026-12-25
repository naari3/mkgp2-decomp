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
inline TextManager::~TextManager() {}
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
void CardPrintJob_KickFontTransfer();
unsigned char CardPrintJob_TickFontTransfer(void *);
void ServiceLatchAux96_Set(int);
void ServiceLatchAux97_Set(int);
#include "game/BootDispatcher.h"
void VBlankValue_Set(int);
void VBlankEnable_Set(int);
void ServiceButtonExtra_Set(int);
unsigned char ServiceEnable_Get();
unsigned char GetVBlankFlag();
unsigned char Backup_GetMinutesSinceBoot(int);
#include "game/Sci2CardRW.h"
void CardPrinterChecker_DrawStatusErrorLabel(int);
int NamCam_Init();
void NamCam_End();
int NamCam_GetImageHandle(void **, int);
int NamCam_LoadImage(void *, void *, void *);
int NamCam_TickShutdownCountdown();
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
    CardDrawLine((CardTextLine *)((unsigned char *)g_steerCheckerLines + offset) + isJapanese());
}
static inline void CardDrawFrame() {
    ResCtrl rc;
    rc.mode = 2;
    rc.width = 540.0f; rc.height = 380.0f;
    rc.Show(320.0f, 240.0f, 1.0f);
    rc.SetColor(0xFFFFFF7F);
    SpriteHandle_DrawOnce(&rc, 7);
}
#define CardMicroseconds(ticks) (((ticks) * 8) / ((*(unsigned int *)0x800000F8 / 4) / 125000))
static inline void CardDrawWait(unsigned int offset) {
    CardDrawLine((CardTextLine *)((unsigned char *)g_buttonCheckerLines + offset) + isJapanese());
}
static inline void CardDrawCamera(unsigned int offset) {
    CardDrawLine((CardTextLine *)((unsigned char *)g_cameraCheckerTexts + offset) + isJapanese());
}
#endif

