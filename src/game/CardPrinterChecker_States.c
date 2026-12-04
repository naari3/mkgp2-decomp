/*
 * CardPrinterChecker state handlers and error overlay, 0x8008F074..0x8008F4CC.
 * The checker keeps its current state as a C++ pointer-to-member at +0x0.
 */

#include "game/types/CardPrinterStatePtr.h"

#include "game/types/CardPrinterChecker.h"

extern CardPrinterStatePtr CardPrinterChecker_State_CardResetWait_data_803FE8E4; /* State_CleaningWait */
extern CardPrinterStatePtr CardPrinterChecker_State_CleaningWait_data_803FE8F0; /* State_CardEjectWait */
extern CardPrinterStatePtr CardPrinterChecker_State_CardEjectWait_data_803FE8FC; /* State_Finished */
extern CardPrinterStatePtr g_printerCheckerStates; /* State_Finished, after an error */

#include "game/types/BackupData.h"
extern BackupData g_backupData;

void DebugPrintf(const char *fmt, ...);
int isJapanese(void);
void TexMgr_DrawText_Format_Variant3(int mode, const char *fmt, float x, float y, ...);

unsigned char card_eject_state_machine(void);
unsigned char card_cleaning_state_machine(void);
unsigned char card_eject_init(void);
unsigned char card_send_cleaning_cmd_init(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_IsCardInReader(void);
int Sci2Card_ClassifyStatusToCode(void);
unsigned char Sci2Card_WaitCleaningComplete(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsIdleOrExhausted(void *card);
unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
void Sci2Card_BeginReset(void);
unsigned char Sci2Card_GetResponseStatus(void *card, unsigned char *s1, unsigned char *s2, unsigned char *s3);
void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Backup_PublishShadowCopy_Inline(void);

/* Never emitted; its literal puts the overlay title first in the string pool. */
static void CardPrinterChecker_PoolTitle(void)
{
    DebugPrintf("CLEANING START");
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
    self->state = CardPrinterChecker_State_CardEjectWait_data_803FE8FC;
    self->stage = 0;
    return 1;
}

int CardPrinterChecker_State_CleaningWait(CardPrinterChecker *self)
{
    void *card;

    if (!Sci2Card_WaitCleaningComplete()) {
        return 0;
    }
    card = Sci2Card_Singleton_Get();
    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
        DebugPrintf("cleaning ok\n");
        self->state = CardPrinterChecker_State_CleaningWait_data_803FE8F0;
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
    self->state = CardPrinterChecker_State_CardResetWait_data_803FE8E4;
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
    TexMgr_DrawText_Format_Variant3(1, "CLEANING START", 236 - (isJapanese() == 1 ? 40 : 0), 28.0f);

    switch (self->stage) {
    case 2:
        TexMgr_DrawText_Format_Variant3(0, "STARTING CARD R/W CLEANING", 180.0f, 184.0f);
        TexMgr_DrawText_Format_Variant3(0, "PLASE INSERT CLEANING CARD", (isJapanese() == 1 ? 16 : 0) + 164, 216.0f);
        break;
    case 3:
        TexMgr_DrawText_Format_Variant3(0, "NOW CLEANING", 260.0f, 184.0f);
        TexMgr_DrawText_Format_Variant3(0, "PLEASE WAIT A MOMENT", 206.0f, 216.0f);
        break;
    case 4:
        TexMgr_DrawText_Format_Variant3(0, "CLEANING COMPLETE", 218.0f, 184.0f);
        TexMgr_DrawText_Format_Variant3(0, "PLEASE REMOVE CLEANING CARD", 176.0f, 216.0f);
        break;
    }
}

