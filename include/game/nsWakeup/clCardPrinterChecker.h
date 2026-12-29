#ifndef GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
#define GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
#include "game/InputButtons.h"
#include "game/types/nsWakeup.h"
extern "C" {
extern const char *const g_printerCheckerTexts[26] = {
    "係員を呼んでください",
    "Please call an attendant",
    "カードR／Wは使用できません",
    "Card R/W is out of order",
    "アイテムボタンまたは対戦キャンセルボタンを押してください",
    "Press Item button or Versus Cancel button",
    "カードが払い出されます",
    "Card will be ejected",
    "カードをお取りください",
    "Take card",
    "カードR／Wのクリーニング時期です",
    "Please clean the card R/W",
    "カードR／Wのクリーニングを実行してください",
    "",
    "起動後にカードクリーニングを",
    "          Skip",
    "して下さい",
    "Please clean the card R/W",
    "",
    "when activating",
    "カードクリーニングを",
    "Card R/W will be cleaned",
    "実行します",
    "",
    "スキップ",
    "Skip"
};
}
namespace nsWakeup {
struct clCardPrinterChecker : clInterface {
    CardStep step; int result; unsigned char selected, pad19[3]; int frames; float leftX,rightX,y; int choice; std::auto_ptr<PrintState> job; unsigned int started; int error;
    clCardPrinterChecker() : step(__ptmf_null), result(0), selected(0), frames(0), leftX(0.0f), rightX(32.0f), y(32.0f), choice(-1), job(new PrintState) {
        leftX = 176.0f;
        rightX = 464.0f;
        y = 224.0f;
    }
    void DrawLeftChoice() {
        ResCtrl rc;
        rc.resId = RES_SEL_BLUE_DISC_0 + (frames >> 4) % 5;
        rc.Show(leftX, y);
        rc.DrawOnce(0);
    }
    int StepStart() {
        Sci2Card *card = Sci2Card_Singleton_Get();
        if (!card->IsIdleOrExhausted()) return CHECK_BUSY;
        if (card->IsReplyOk() == 1) {
            DebugPrintf("trans extend font to card printer\n");
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::StepWaitFontTransfer);
            started = OSGetTick();
            CardPrintJob_KickFontTransfer();
            return CHECK_BUSY;
        }
        return CleaningError();
    }
    int StepNoCardPrinter() {
        DebugPrintf("no used card printer\n"); return CHECK_NG;
    }
    int StepWaitFontTransfer() {
        Sci2Card_Singleton_Get();
        if (!CardPrintJob_TickFontTransfer()) return CHECK_BUSY;
        if (Sci2Card_GetJobResult() != 1) {
            DebugPrintf("card printer no exec\n");
            return CleaningError();
        }
        DebugPrintf("transfer time is %f\n", (float)OSTicksToMicroseconds(OSGetTick() - started) / 1000000.0f);
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        DebugPrintf("card remain check\n");
        if (!Sci2Card_BeginStatus())
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return CHECK_BUSY;
    }
    int WaitStatus() {
        DebugPrintf("wait status\n");
        if (!Sci2Card_BeginStatus())
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return CHECK_BUSY;
    }
    int SetupCleaning() {
        if (!Sci2Card_WaitStatus()) return CHECK_BUSY;
        if (Sci2Card_GetJobResult() != 1) return CleaningError();
        if (!Sci2Card_IsCardInReader()) return SelectCleaning();
        DebugPrintf("card eject\n");
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd);
        result = 4;
        card_eject_init(); return CHECK_BUSY;
    }
    int RemainCardJobEnd() {
        if (!card_eject_state_machine()) return CHECK_BUSY;
        if (Sci2Card_GetJobResult() != 1) {
            if (Sci2Card_IsCardInReader() == 1) {
                card_eject_init();
                return CHECK_BUSY;
            }
            return CleaningError();
        }
        DebugPrintf("remain card job end \n");
        return SelectCleaning();
    }
    // Unused, but its pointer-to-member constant is in the unit's data (803FE704).
    int RetryEject() {
        card_eject_init();
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd);
        return CHECK_BUSY;
    }
    int SelectCleaning() {
        DebugPrintf("setup cleaning\n");
        unsigned char needsCleaning = 0;
        if (isEnglishVersion() == 0) {
            if (g_backupData.card.printCount >= 100) needsCleaning = 1;
        } else if (Backup_HoursSinceSaveAtLeast(0xA8) == 1)
            needsCleaning = 1;
        if (!needsCleaning) {
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish);
            return CHECK_OK;
        }
        DebugPrintf("cleaning select\n");
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::CleaningSelectInput);
        result = 5;
        return CHECK_BUSY;
    }
    int CleaningSelectInput() {
        ++frames;
        if (!selected) {
            clInputInterface *input = GetInputManager()->GetPlayer(0);
            if (input->IsPressed(INPUT_ITEM) == 1)
                choice = 0;
            else if (input->IsPressed(INPUT_CANCEL) == 1)
                choice = 1;
            if (choice != -1) selected = 1;
        }
        if (choice == 0) {
            DebugPrintf("cancel\n");
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish);
            return CHECK_OK;
        }
        if (choice == 1) {
            DebugPrintf("exec cleaning\n");
            step = PMF_OF_AS(CardStep, &clCardPrinterChecker::ExecCleaning);
            result = 6;
            card_send_insert_cmd_init();
            job->StartCleaning();
        }
        return CHECK_BUSY;
    }
    int ExecCleaning() {
        if (!job->Step()) return CHECK_BUSY;
        if (job->IsSuccess() == 1) return CHECK_OK;
        DebugPrintf("cleaning error\n");
        return CleaningError();
    }
    int Finish() { return state; }
    int WaitHandle() {
        if (!GetInputManager()->GetPlayer(0)->IsPressed(INPUT_TEST)) return CHECK_ERROR;
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::ReadCleaningChoice);
        result = 2;
        return CHECK_ERROR;
    }
    int ReadCleaningChoice() {
        return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM | INPUT_CANCEL) == 0 ? 3 : 4;
    }
    int CleaningError() {
        error = Sci2Card_ClassifyStatusToCode();
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitHandle);
        result = 1;
        CardRwCheckFailed_Set(1); CardRwOff_Set(1); ServiceMenuOpen_Set(1);
        return CHECK_ERROR;
    }
    virtual ~clCardPrinterChecker();
    virtual void Init();
    virtual int Tick();
    virtual void Draw();
    virtual unsigned char Ready();
};
}
inline nsWakeup::clCardPrinterChecker::~clCardPrinterChecker() {}
inline void nsWakeup::clCardPrinterChecker::Init() {
    if (!CardRwAvailable_Get()) {
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::StepNoCardPrinter);
    } else {
        Sci2Card *card = Sci2Card_Singleton_Get();
        DebugPrintf("init card printer\n"); DebugPrintf("get status\n");
        step = PMF_OF_AS(CardStep, &clCardPrinterChecker::StepStart);
        card->SendCmdInit(0);
    }
}

inline int nsWakeup::clCardPrinterChecker::Tick() {
    return PMF_CALL(this, step)();
}

inline void nsWakeup::clCardPrinterChecker::Draw() {
    switch (result) {
    case 1:
        if (isEnglishVersion() == 0) {
            const char *text = g_printerCheckerTexts[isEnglishVersion()];
            TexMgr_DrawText_Format_Variant2(1, 212.0f, 256.0f, "%s", text);
        } else {
            const char *text = g_printerCheckerTexts[isEnglishVersion()];
            TexMgr_DrawText_Format_Variant2(1, 119.0f, 240.0f, "%s", text);
        }
        CardPrinterChecker_DrawStatusErrorLabel(error);
        break;
    case 2: {
        const char *text = g_printerCheckerTexts[2 + isEnglishVersion()];
        TexMgr_DrawText_Format_Variant2(1, float(164 - (isEnglishVersion() == 1 ? 40 : 0)), 256.0f, "%s", text);
        TexMgr_DrawText_Format_Variant2(0, 136.0f, 296.0f, "%s", g_printerCheckerTexts[4 + isEnglishVersion()]);
        break;
    }
    case 3: {
        const char *text = g_printerCheckerTexts[6 + isEnglishVersion()];
        TexMgr_DrawText_Format_Variant2(1, float(200 - (isEnglishVersion() == 1 ? 50 : 0)), 256.0f, "%s", text);
        break;
    }
    case 4: {
        TexMgr_DrawText_Format_Variant2(1, 212.0f, 256.0f, "%s", g_printerCheckerTexts[8 + isEnglishVersion()]);
        ResCtrl rc;
        rc.resId = RES_SEL3_CARD_INSERT;
        rc.Show(320.0f, 348.0f);
        rc.DrawOnce(0);
        break;
    }
    case 5: {
        TexMgr_DrawText_Format_Variant2(0, 152.0f, 184.0f, "%s", g_printerCheckerTexts[12 + isEnglishVersion()]);
        if (isEnglishVersion() == 0) {
            TexMgr_DrawText_Format_Variant2(1, 128.0f, 142.0f, "%s", g_printerCheckerTexts[10 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 104.0f, 288.0f, "%s", g_printerCheckerTexts[14 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 104.0f, 304.0f, "%s", g_printerCheckerTexts[16 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 104.0f, 320.0f, "%s", g_printerCheckerTexts[18 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 392.0f, 288.0f, "%s", g_printerCheckerTexts[20 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 392.0f, 304.0f, "%s", g_printerCheckerTexts[22 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 152.0f, 256.0f, "%s", g_printerCheckerTexts[24 + isEnglishVersion()]);
        } else {
            TexMgr_DrawText_Format_Variant2(1, 110.0f, 158.0f, "%s", g_printerCheckerTexts[10 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 57.0f, 256.0f, "%s", g_printerCheckerTexts[14 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 72.0f, 288.0f, "%s", g_printerCheckerTexts[16 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 72.0f, 304.0f, "%s", g_printerCheckerTexts[18 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 350.0f, 288.0f, "%s", g_printerCheckerTexts[20 + isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0, 360.0f, 304.0f, "%s", g_printerCheckerTexts[22 + isEnglishVersion()]);
        }
        DrawLeftChoice();
        {
            ResCtrl right;
            right.resId = RES_SEL_RED_BUTTON_0 + (frames >> 4) % 4;
            right.Show(rightX, y);
            right.DrawOnce(0);
        }
        break;
    }
    case 6: job->DrawCleaningScreen(); break;
    }
    if (Ready() == 1) CardDrawFrame();
}

inline unsigned char nsWakeup::clCardPrinterChecker::Ready() {
    return result != 0;
}
extern "C" inline clInterface *clCardPrinterChecker_New() { return new clCardPrinterChecker; }
#endif
