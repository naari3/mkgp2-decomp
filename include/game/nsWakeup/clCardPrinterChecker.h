#ifndef GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
#define GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
namespace nsWakeup {
struct clCardPrinterChecker : clInterface {
    CardStep step; int result; unsigned char selected, pad19[3]; int frames; float leftX,rightX,y; int choice; std::auto_ptr<PrintState> job; unsigned int started; int error;
    clCardPrinterChecker() : step(__ptmf_null), result(0), selected(0), frames(0), leftX(0.0f), rightX(32.0f), y(32.0f), choice(-1), job(new PrintState) { leftX=176.0f; rightX=464.0f; y=224.0f; }
    void DrawLeftChoice() {
        ResCtrl rc;
        rc.resId = 0x891 + (frames >> 4) % 5;
        rc.Show(leftX, y, 1.0f);
        SpriteHandle_DrawOnce(&rc, 0);
    }
    int StepStart() {
        PrintObject *self=this;
        Sci2Card *card = Sci2Card_Singleton_Get();
        if (!Sci2Card_IsIdleOrExhausted(card)) return CHECK_BUSY;
        if (Sci2Card_IsReplyOk(card)==1) {
            DebugPrintf(g_printerFontTransferMsg);
            self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::StepWaitFontTransfer);
            self->started=OSGetTick();
            CardPrintJob_KickFontTransfer();
            return CHECK_BUSY;
        }
        return self->CleaningError();
    }
    int StepNoCardPrinter() {
        DebugPrintf(g_printerJobMsgs); return CHECK_NG;
    }
    int StepWaitFontTransfer() {
        PrintObject *self=this;
        const char *messages=kMsgChecking;
        Sci2Card_Singleton_Get();
        if (!CardPrintJob_TickFontTransfer()) return CHECK_BUSY;
        if (Sci2Card_GetPrintErrorCode()!=1) {
            DebugPrintf(messages+0x608);
            return self->CleaningError();
        }
        DebugPrintf(messages+0x620, (float)CardMicroseconds(OSGetTick()-self->started)/1000000.0f);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        DebugPrintf(messages+0x638);
        if (!Sci2Card_BeginSpace()) self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return CHECK_BUSY;
    }
    int WaitStatus() {
        PrintObject *self=this;
        DebugPrintf(g_printerCheckerMsgs);
        if (!Sci2Card_BeginSpace()) self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return CHECK_BUSY;
    }
    int SetupCleaning() {
        PrintObject *self=this;
        const char *messages=kMsgChecking;
        if (!Sci2Card_WaitPingStatus()) return CHECK_BUSY;
        if (Sci2Card_GetPrintErrorCode()!=1) return self->CleaningError();
        if (!Sci2Card_IsCardInReader()) return self->SelectCleaning(messages);
        DebugPrintf(messages+0x680);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd); self->result=4;
        card_eject_init(); return CHECK_BUSY;
    }
    int RemainCardJobEnd() {
        PrintObject *self=this;
        const char *messages=kMsgChecking;
        if (!card_eject_state_machine()) return CHECK_BUSY;
        if (Sci2Card_GetPrintErrorCode()!=1) {
            if (Sci2Card_IsCardInReader()==1) { card_eject_init(); return CHECK_BUSY; }
            return self->CleaningError();
        }
        DebugPrintf(messages+0x68C);
        return self->SelectCleaning(messages);
    }
    // Unused, but its pointer-to-member constant is in the unit's data (803FE704).
    int RetryEject() {
        card_eject_init();
        step=PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd);
        return CHECK_BUSY;
    }
    int SelectCleaning(const char *messages) {
        PrintObject *self=this;
        DebugPrintf(messages+0x65C);
        unsigned char needsCleaning=0;
        if (isEnglishVersion()==0) {
            if (g_backupData.card.printCount>=100) needsCleaning=1;
        } else if (Backup_HoursSinceSaveAtLeast(0xA8)==1) needsCleaning=1;
        if (!needsCleaning) { self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish); return CHECK_OK; }
        DebugPrintf(messages+0x66C);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::CleaningSelectInput); self->result=5;
        return CHECK_BUSY;
    }
    int CleaningSelectInput() {
        PrintObject *self=this;
        ++self->frames;
        if (!self->selected) {
            clInputInterface *input=InputMgr_GetPlayer(GetInputManager(),0);
            if (input->IsPressed(0x2000)==1) self->choice=0;
            else if (input->IsPressed(0x400)==1) self->choice=1;
            if (self->choice!=-1) self->selected=1;
        }
        if (self->choice==0) {
            DebugPrintf("cancel\n"); self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish); return CHECK_OK;
        }
        if (self->choice==1) {
            DebugPrintf(g_printerCleaningMsg);
            self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::ExecCleaning); self->result=6;
            card_send_cleaning_cmd_init();
            self->job->StartCleaning();
        }
        return CHECK_BUSY;
    }
    int ExecCleaning() {
        PrintObject *self=this;
        if (!self->job->IsRunning()) return CHECK_BUSY;
        if (self->job->IsSuccess()==1) return CHECK_OK;
        DebugPrintf(g_printerCleaningErrorMsg);
        return self->CleaningError();
    }
    int Finish() {
        CardTaskObject *self=this; return self->state; }
    int WaitHandle() {
        PrintObject *self=this;
        if (!InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)) return CHECK_ERROR;
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::ReadCleaningChoice); self->result=2;
        return CHECK_ERROR;
    }
    int ReadCleaningChoice() {
        return InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x2400) == 0 ? 3 : 4;
    }
    int CleaningError() {
        PrintObject *self=this;
        self->error=Sci2Card_ClassifyStatusToCode();
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitHandle); self->result=1;
        ServiceLatchAux96_Set(1); CardRwOff_Set(1); ServiceMenuOpen_Set(1);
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
    PrintObject *self=this;

    if (!CardRwAvailable_Get()) { self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::StepNoCardPrinter); }
    else {
        Sci2Card *card=Sci2Card_Singleton_Get();
        DebugPrintf("init card printer\n"); DebugPrintf("get status\n");
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::StepStart);
        Sci2Card_SendCmdRetry(card,0);
    }
}
inline int nsWakeup::clCardPrinterChecker::Tick() {
    PrintObject *self=this;
 return PMF_CALL(self, self->step)(); }
inline void nsWakeup::clCardPrinterChecker::Draw() {
    PrintObject *self=this;

    switch (self->result) {
    case 1:
        if (isEnglishVersion()==0) {
            const char *text=(const char *)g_printerCheckerTexts[isEnglishVersion()];
            TexMgr_DrawText_Format_Variant2(1,212.0f,256.0f,"%s",text);
        } else {
            const char *text=(const char *)g_printerCheckerTexts[isEnglishVersion()];
            TexMgr_DrawText_Format_Variant2(1,119.0f,240.0f,"%s",text);
        }
        CardPrinterChecker_DrawStatusErrorLabel(self->error);
        break;
    case 2: {
        const char *text=(const char *)g_printerCheckerTexts[2+isEnglishVersion()];
        TexMgr_DrawText_Format_Variant2(1,float(164-(isEnglishVersion()==1 ? 40:0)),256.0f,"%s",text);
        TexMgr_DrawText_Format_Variant2(0,136.0f,296.0f,"%s",(const char *)g_printerCheckerTexts[4+isEnglishVersion()]);
        break;
    }
    case 3: {
        const char *text=(const char *)g_printerCheckerTexts[6+isEnglishVersion()];
        TexMgr_DrawText_Format_Variant2(1,float(200-(isEnglishVersion()==1 ? 50:0)),256.0f,"%s",text);
        break;
    }
    case 4: {
        TexMgr_DrawText_Format_Variant2(1,212.0f,256.0f,"%s",(const char *)g_printerCheckerTexts[8+isEnglishVersion()]);
        ResCtrl rc;
        rc.resId=0x735; rc.Show(320.0f,348.0f,1.0f);
        SpriteHandle_DrawOnce(&rc,0);
        break;
    }
    case 5: {
        TexMgr_DrawText_Format_Variant2(0,152.0f,184.0f,"%s",(const char *)g_printerCheckerTexts[12+isEnglishVersion()]);
        if (isEnglishVersion()==0) {
            TexMgr_DrawText_Format_Variant2(1,128.0f,142.0f,"%s",(const char *)g_printerCheckerTexts[10+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,288.0f,"%s",(const char *)g_printerCheckerTexts[14+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,304.0f,"%s",(const char *)g_printerCheckerTexts[16+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,320.0f,"%s",(const char *)g_printerCheckerTexts[18+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,392.0f,288.0f,"%s",(const char *)g_printerCheckerTexts[20+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,392.0f,304.0f,"%s",(const char *)g_printerCheckerTexts[22+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,152.0f,256.0f,"%s",(const char *)g_printerCheckerTexts[24+isEnglishVersion()]);
        } else {
            TexMgr_DrawText_Format_Variant2(1,110.0f,158.0f,"%s",(const char *)g_printerCheckerTexts[10+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,57.0f,256.0f,"%s",(const char *)g_printerCheckerTexts[14+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,72.0f,288.0f,"%s",(const char *)g_printerCheckerTexts[16+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,72.0f,304.0f,"%s",(const char *)g_printerCheckerTexts[18+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,350.0f,288.0f,"%s",(const char *)g_printerCheckerTexts[20+isEnglishVersion()]);
            TexMgr_DrawText_Format_Variant2(0,360.0f,304.0f,"%s",(const char *)g_printerCheckerTexts[22+isEnglishVersion()]);
        }
        self->DrawLeftChoice();
        { ResCtrl right;
        right.resId=0x896+(self->frames>>4)%4;
        right.Show(self->rightX,self->y,1.0f);
        SpriteHandle_DrawOnce(&right,0); }
        break;
    }
    case 6: self->job->DrawErrorOverlay(); break;
    }
    if (self->Ready()==1) CardDrawFrame();
}
inline unsigned char nsWakeup::clCardPrinterChecker::Ready() {
    PrintObject *self=this;
 return self->result!=0; }
extern "C" inline clInterface *clCardPrinterChecker_New() { return new PrintObject; }
#endif
