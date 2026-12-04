/* ---- UI_PlaySeToggle.c ---- */
extern void SoundMgr_Play(int);

#pragma exceptions on
void UI_PlaySeToggle(int flag) {
    if (flag == 0) {
        SoundMgr_Play(0x4E);
    } else {
        SoundMgr_Play(0x4F);
    }
}

/* ---- UISoundClSound4D.c ---- */
extern void ClSound_Stop(int id);

#pragma exceptions on
void UI_PlaySeClSound4D(void) {
    ClSound_Stop(0x4D);
}

/* ---- UI_PlaySeDecide.c ---- */
extern void SoundMgr_Play(int);

#pragma exceptions on
void UI_PlaySeDecide(void) {
    SoundMgr_Play(0x4D);
}

/* ---- UISeHelpers.c ---- */
#pragma push
#pragma use_lmw_stmw on
/*
 * UI sound-effect helpers @ 0x801FE1D0..0x801FE3BC.
 * Small SoundMgr_Play wrappers used by menu / result scenes.
 */

extern void SoundMgr_Play(int id);
extern int isJapanese(void);

/* Hooks with no sound left in them. */
void UiSE_PanelClose(void) {
}

void UiSE_PanelOpen(void) {
}

void UiSE_NamCamDone(void) {
    SoundMgr_Play(0x16);
}

void UiSE_TimeVoice(int time) {
    if (time == 300) {
        if (isJapanese() == 0) {
            SoundMgr_Play(0x12);
        } else {
            SoundMgr_Play(0x11);
        }
    } else if (time == 180) {
        SoundMgr_Play(0x13);
    } else if (time == 120) {
        SoundMgr_Play(0x14);
    } else if (time == 60) {
        SoundMgr_Play(0x15);
    }
}

void UiSE_CountdownTick(int time) {
    if (time == 180 || time == 120 || time == 60) {
        SoundMgr_Play(3);
    }
}

/* The entered card name is not allowed. */
void UiSE_NameRejected(void) {
    SoundMgr_Play(0xC);
}

/* One character erased in the name entry. */
void UiSE_Backspace(void) {
    SoundMgr_Play(0xB);
}

void UiSE_Decide(void) {
    SoundMgr_Play(8);
}

void UiSE_KeyPress(void) {
    SoundMgr_Play(9);
}

void UiSE_Decide2(void) {
    SoundMgr_Play(8);
}

void UiSE_CursorMove(void) {
    SoundMgr_Play(6);
}

void UiSE_SelectChange(void) {
    SoundMgr_Play(5);
}

/* clMnSetting::cup, written from C. */
void clMnSetting_SetCup(char *self, int value) {
    *(int *)(self + 0x174) = value;
}
#pragma pop
