#ifndef GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
#define GAME_NSWAKEUP_CLCARDPRINTERCHECKER_H
namespace nsWakeup {
struct clCardPrinterChecker : clInterface {
    CardStep step; int result; unsigned char selected, pad19[3]; int frames; float leftX,rightX,y; int choice; VHolder<PrintState> job; unsigned int started; int error;
    clCardPrinterChecker() : step(lbl_803F1C68), result(0), selected(0), frames(0), leftX(0.0f), rightX(32.0f), y(32.0f), choice(-1), job(new PrintState) { leftX=176.0f; rightX=464.0f; y=224.0f; }
    void DrawLeftChoice() {
        ResCtrl rc;
        rc.resId = 0x891 + (frames >> 4) % 5;
        rc.Show(leftX, y, 1.0f);
        SpriteHandle_DrawOnce(&rc, 0);
    }
    int StepStart() {
        PrintObject *self=this;
        void *card = Sci2Card_Singleton_Get();
        if (!Sci2Card_IsIdleOrExhausted(card)) return 1;
        if (Sci2Card_IsStatusOkNonTerm(card)==1) {
            DebugPrintf(lbl_80312E1C);
            self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::StepWaitFontTransfer);
            self->started=OSGetTick();
            CardPrintJob_KickFontTransfer();
            return 1;
        }
        return self->CleaningError();
    }
    int StepNoCardPrinter() {
        DebugPrintf(CardTaskPrintJob_StepNoCardPrinter_rodata_80312E40); return 4;
    }
    int StepWaitFontTransfer() {
        PrintObject *self=this;
        const char *messages=Card_rodata_80312850;
        if (!CardPrintJob_TickFontTransfer(Sci2Card_Singleton_Get())) return 1;
        if (Sci2Card_GetPrintErrorCode()!=1) {
            DebugPrintf(messages+0x608);
            return self->CleaningError();
        }
        DebugPrintf(messages+0x620, (float)CardMicroseconds(OSGetTick()-self->started)/1000000.0f);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        DebugPrintf(messages+0x638);
        if (!Sci2Card_BeginSpace()) self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return 1;
    }
    int WaitStatus() {
        PrintObject *self=this;
        DebugPrintf(CardPrinterChecker_State_WaitStatus_rodata_80312E9C);
        if (!Sci2Card_BeginSpace()) self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitStatus);
        else self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::SetupCleaning);
        return 1;
    }
    int SetupCleaning() {
        PrintObject *self=this;
        const char *messages=Card_rodata_80312850;
        if (!Sci2Card_WaitPingStatus()) return 1;
        if (Sci2Card_GetPrintErrorCode()!=1) return self->CleaningError();
        if (!Sci2Card_GetByteFlag1224()) return self->SelectCleaning(messages);
        DebugPrintf(messages+0x680);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd); self->result=4;
        card_eject_init(); return 1;
    }
    int RemainCardJobEnd() {
        PrintObject *self=this;
        const char *messages=Card_rodata_80312850;
        if (!card_eject_state_machine()) return 1;
        if (Sci2Card_GetPrintErrorCode()!=1) {
            if (Sci2Card_GetByteFlag1224()==1) { card_eject_init(); return 1; }
            return self->CleaningError();
        }
        DebugPrintf(messages+0x68C);
        return self->SelectCleaning(messages);
    }
    // Unused, but its pointer-to-member constant is in the unit's data (803FE704).
    int RetryEject() {
        card_eject_init();
        step=PMF_OF_AS(CardStep, &clCardPrinterChecker::RemainCardJobEnd);
        return 1;
    }
    int SelectCleaning(const char *messages) {
        PrintObject *self=this;
        DebugPrintf(messages+0x65C);
        unsigned char needsCleaning=0;
        if (isJapanese()==0) {
            if (lbl_80598A60.printCount>=100) needsCleaning=1;
        } else if (Backup_GetMinutesSinceBoot(0xA8)==1) needsCleaning=1;
        if (!needsCleaning) { self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish); return 2; }
        DebugPrintf(messages+0x66C);
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::CleaningSelectInput); self->result=5;
        return 1;
    }
    int CleaningSelectInput() {
        PrintObject *self=this;
        ++self->frames;
        if (!self->selected) {
            ServiceInput *input=InputMgr_GetPlayer(GetInputManager(),0);
            if (input->Held(0x2000)==1) self->choice=0;
            else if (input->Held(0x400)==1) self->choice=1;
            if (self->choice!=-1) self->selected=1;
        }
        if (self->choice==0) {
            DebugPrintf(lbl_806D3328); self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::Finish); return 2;
        }
        if (self->choice==1) {
            DebugPrintf(lbl_80312EF4);
            self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::ExecCleaning); self->result=6;
            card_send_cleaning_cmd_init();
            CardPrinterChecker_StartCleaningJob(self->job.p);
        }
        return 1;
    }
    int ExecCleaning() {
        PrintObject *self=this;
        if (!CardTaskPrintJob_IsRunning_Thunk(self->job.p)) return 1;
        if (CardTaskPrintJob_IsSuccess(self->job.p)==1) return 2;
        DebugPrintf(lbl_80312F04);
        return self->CleaningError();
    }
    int Finish() {
        CardTaskObject *self=this; return self->state; }
    int WaitHandle() {
        PrintObject *self=this;
        if (!InputMgr_GetPlayer(GetInputManager(),0)->Held(0x1000)) return 3;
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::ReadCleaningChoice); self->result=2;
        return 3;
    }
    int ReadCleaningChoice() {
        return InputMgr_GetPlayer(GetInputManager(),0)->Held(0x2400) == 0 ? 3 : 4;
    }
    int CleaningError() {
        PrintObject *self=this;
        self->error=Sci2Card_ClassifyStatusToCode();
        self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::WaitHandle); self->result=1;
        ServiceLatchAux96_Set(1); ServiceValue_Set(1); ServiceButtonExtra_Set(1);
        return 3;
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

    if (!ServiceEnable_Get()) { self->step=PMF_OF_AS(CardStep, &clCardPrinterChecker::StepNoCardPrinter); }
    else {
        void *card=Sci2Card_Singleton_Get();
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
        if (isJapanese()==0) {
            const char *text=(const char *)CardPrinterChecker_Draw_rodata_80312BA8[isJapanese()];
            TexMgr_DrawText_Format_Variant2(1,212.0f,256.0f,lbl_806D32EC,text);
        } else {
            const char *text=(const char *)CardPrinterChecker_Draw_rodata_80312BA8[isJapanese()];
            TexMgr_DrawText_Format_Variant2(1,119.0f,240.0f,lbl_806D32EC,text);
        }
        CardPrinterChecker_DrawStatusErrorLabel(self->error);
        break;
    case 2: {
        const char *text=(const char *)CardPrinterChecker_Draw_rodata_80312BA8[2+isJapanese()];
        TexMgr_DrawText_Format_Variant2(1,float(164-(isJapanese()==1 ? 40:0)),256.0f,lbl_806D32EC,text);
        TexMgr_DrawText_Format_Variant2(0,136.0f,296.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[4+isJapanese()]);
        break;
    }
    case 3: {
        const char *text=(const char *)CardPrinterChecker_Draw_rodata_80312BA8[6+isJapanese()];
        TexMgr_DrawText_Format_Variant2(1,float(200-(isJapanese()==1 ? 50:0)),256.0f,lbl_806D32EC,text);
        break;
    }
    case 4: {
        TexMgr_DrawText_Format_Variant2(1,212.0f,256.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[8+isJapanese()]);
        ResCtrl rc;
        rc.resId=0x735; rc.Show(320.0f,348.0f,1.0f);
        SpriteHandle_DrawOnce(&rc,0);
        break;
    }
    case 5: {
        TexMgr_DrawText_Format_Variant2(0,152.0f,184.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[12+isJapanese()]);
        if (isJapanese()==0) {
            TexMgr_DrawText_Format_Variant2(1,128.0f,142.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[10+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,288.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[14+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,304.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[16+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,104.0f,320.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[18+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,392.0f,288.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[20+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,392.0f,304.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[22+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,152.0f,256.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[24+isJapanese()]);
        } else {
            TexMgr_DrawText_Format_Variant2(1,110.0f,158.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[10+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,57.0f,256.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[14+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,72.0f,288.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[16+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,72.0f,304.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[18+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,350.0f,288.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[20+isJapanese()]);
            TexMgr_DrawText_Format_Variant2(0,360.0f,304.0f,lbl_806D32EC,(const char *)CardPrinterChecker_Draw_rodata_80312BA8[22+isJapanese()]);
        }
        self->DrawLeftChoice();
        { ResCtrl right;
        right.resId=0x896+(self->frames>>4)%4;
        right.Show(self->rightX,self->y,1.0f);
        SpriteHandle_DrawOnce(&right,0); }
        break;
    }
    case 6: CardPrinterChecker_DrawErrorOverlay(self->job.p); break;
    }
    if (self->Ready()==1) CardDrawFrame();
}
inline unsigned char nsWakeup::clCardPrinterChecker::Ready() {
    PrintObject *self=this;
 return self->result!=0; }
extern "C" inline clInterface *CardTaskPrintJob_New() { return new PrintObject; }
#endif
