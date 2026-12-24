/*
 * CardPrinterChecker state handlers and error overlay, 0x8008F074..0x8008F4CC.
 * The checker keeps its current state as a C++ pointer-to-member at +0x0.
 */

#include "game/types/CardPrinterStatePtr.h"

#include "game/types/CardPrinterChecker.h"

extern CardPrinterStatePtr g_printerStateCleaningWait;
extern CardPrinterStatePtr g_printerStateCardEjectWait;
extern CardPrinterStatePtr g_printerStateFinished;
extern CardPrinterStatePtr g_printerCheckerStates; /* State_Finished, after an error */

#include "game/types/BackupData.h"
#include "game/BootDispatcher.h"
extern BackupData g_backupData;

void DebugPrintf(const char *fmt, ...);
void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...);

unsigned char card_eject_state_machine(void);
unsigned char card_cleaning_state_machine(void);
unsigned char card_eject_init(void);
unsigned char card_send_cleaning_cmd_init(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_IsCardInReader(void);
int Sci2Card_ClassifyStatusToCode(void);
unsigned char Sci2Card_WaitCleaningComplete(void);
typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
Sci2Card *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsIdleOrExhausted(Sci2Card *card);
unsigned char Sci2Card_IsStatusOkNonTerm(Sci2Card *card);
void Sci2Card_BeginReset(void);
unsigned char Sci2Card_GetResponseStatus(Sci2Card *card, unsigned char *s1, unsigned char *s2, unsigned char *s3);
void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Backup_PublishShadowCopy_Inline(void);

/* The overlay title. A plain static function defined first: it is generated
 * (title string, 28.0 and the int-to-float constant pooled) before the
 * state handlers, then inlined into CardPrinterChecker_DrawErrorOverlay. */
static void CardPrinterChecker_DrawTitle(void)
{
    TexMgr_DrawText_Format_Variant3(1, 236 - (isJapanese() == 1 ? 40 : 0), 28.0f, "CLEANING START");
}

#pragma exceptions on

/* The state the checker parks in once the cleaning job ends, with or
 * without an error: every frame reports the job finished. */
int CardPrinterChecker_State_Finished(CardPrinterChecker *self)
{
    return 1;
}

int CardPrinterChecker_State_CardEjectWait(CardPrinterChecker *self)
{
    if (!card_eject_state_machine()) {
        return 0;
    }
    if (Sci2Card_GetPrintErrorCode() != 1) {
        if (Sci2Card_IsCardInReader() == 1) {
            card_eject_init();
            return 0;
        }
        self->state = g_printerCheckerStates;
        self->stage = 0;
        self->errorCode = Sci2Card_ClassifyStatusToCode();
        return 1;
    }
    DebugPrintf("ccard eject ok\n");
    self->state = g_printerStateFinished;
    self->stage = 0;
    return 1;
}

int CardPrinterChecker_State_CleaningWait(CardPrinterChecker *self)
{
    Sci2Card *card;

    if (!Sci2Card_WaitCleaningComplete()) {
        return 0;
    }
    card = Sci2Card_Singleton_Get();
    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
        DebugPrintf("cleaning ok\n");
        self->state = g_printerStateCardEjectWait;
        card_eject_init();
        self->stage = 4;
        g_backupData.printCount = 0;
        Backup_PublishShadowCopy_Inline();
        return 0;
    }
    DebugPrintf("cleaning error\n");
    self->state = g_printerCheckerStates;
    self->stage = 0;
    self->errorCode = Sci2Card_ClassifyStatusToCode();
    return 1;
}

int CardPrinterChecker_State_CardResetWait(CardPrinterChecker *self)
{
    int code;

    if (!card_cleaning_state_machine()) {
        return 0;
    }
    code = Sci2Card_GetPrintErrorCode();
    if (code != 1) {
        if (code == 6) {
            card_send_cleaning_cmd_init();
            return 0;
        }
        self->state = g_printerCheckerStates;
        self->stage = 0;
        self->errorCode = Sci2Card_ClassifyStatusToCode();
        return 1;
    }
    self->state = g_printerStateCleaningWait;
    self->stage = 3;
    Sci2Card_BeginReset();
    return 0;
}

void CardPrinterChecker_DrawErrorOverlay(CardPrinterChecker *self)
{
    unsigned char s3;
    unsigned char s2;
    unsigned char s1;

    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &s1, &s2, &s3);
    CardPrinterChecker_DrawResponseStatusBytes(s1, s2, s3);
    CardPrinterChecker_DrawTitle();

    switch (self->stage) {
    case 2:
        TexMgr_DrawText_Format_Variant3(0, 180.0f, 184.0f, "STARTING CARD R/W CLEANING");
        TexMgr_DrawText_Format_Variant3(0, (isJapanese() == 1 ? 16 : 0) + 164, 216.0f, "PLASE INSERT CLEANING CARD");
        break;
    case 3:
        TexMgr_DrawText_Format_Variant3(0, 260.0f, 184.0f, "NOW CLEANING");
        TexMgr_DrawText_Format_Variant3(0, 206.0f, 216.0f, "PLEASE WAIT A MOMENT");
        break;
    case 4:
        TexMgr_DrawText_Format_Variant3(0, 218.0f, 184.0f, "CLEANING COMPLETE");
        TexMgr_DrawText_Format_Variant3(0, 176.0f, 216.0f, "PLEASE REMOVE CLEANING CARD");
        break;
    }
}


/* The checker's states as pointer-to-member constants { this delta, -1 (not
 * virtual), handler }, .data 0x803FE8D8..0x803FE918 in this order; the last
 * one sends the checker to State_Finished after an error. */
CardPrinterStatePtr g_printerStateCardResetWait = { 0, -1, (void *)CardPrinterChecker_State_CardResetWait };
CardPrinterStatePtr g_printerStateCleaningWait = { 0, -1, (void *)CardPrinterChecker_State_CleaningWait };
CardPrinterStatePtr g_printerStateCardEjectWait = { 0, -1, (void *)CardPrinterChecker_State_CardEjectWait };
CardPrinterStatePtr g_printerStateFinished = { 0, -1, (void *)CardPrinterChecker_State_Finished };
CardPrinterStatePtr g_printerCheckerStates = { 0, -1, (void *)CardPrinterChecker_State_Finished };
