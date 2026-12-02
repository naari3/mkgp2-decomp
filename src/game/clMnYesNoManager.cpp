#include "game/types/clMnYesNo.h"

/* Reuse the original RTTI records through the CW cast runtime. */
extern "C" {
void *__dynamic_cast(void *, int, void *, void *, int);
extern unsigned char FlowTask_RTTI_806D02A0[8];
extern unsigned char YesNoTask_RTTI_806D02A8[8];
extern unsigned char YesNoButtonL_RTTI_806D02C0[8];
extern unsigned char YesNoButtonR_RTTI_806D02C8[8];
}

static inline clMnYesNoWindow *CastYesNoTask(clMnTaskInterface *task) {
    return (clMnYesNoWindow *)__dynamic_cast(task, 0, YesNoTask_RTTI_806D02A8, FlowTask_RTTI_806D02A0, 0);
}

static inline clMnSelYes *CastYesNoButtonL(clMnTaskInterface *task) {
    return (clMnSelYes *)__dynamic_cast(task, 0, YesNoButtonL_RTTI_806D02C0, FlowTask_RTTI_806D02A0, 0);
}

static inline clMnSelNo *CastYesNoButtonR(clMnTaskInterface *task) {
    return (clMnSelNo *)__dynamic_cast(task, 0, YesNoButtonR_RTTI_806D02C8, FlowTask_RTTI_806D02A0, 0);
}

/*
 * clMnYesNoInterface base ctor and the yes/no popup service (0x80207324..0x80207E3C):
 * open/close entry points, option queries and service init/shutdown.
 */

extern "C" {
void DebugPrintf(const char *fmt, ...);
int YesNo_GetButtonRes(int msg);
int YesNo_GetButtonResAlt(int msg);
const char *YesNo_GetText(int msg, int line);
const char *YesNo_GetTextAlt(int msg, int line);
clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id);
extern const float lbl_806DAB34;
extern const float lbl_806DAB38;
extern const float lbl_806DAB3C;
extern const float lbl_806DAB98;
extern const float lbl_806DABA4;
extern const char lbl_803C2764[];
extern const char lbl_803C2780[];
extern FlowSceneList *lbl_806D19F8;
extern int lbl_806D19FC;

void YesNo_ShowButtonText(bool show);
void clMnYesNoManager_Draw(void);
void clMnYesNoManager_Update(void);
int YesNo_IsOpen(void);
int YesNo_Finish(void);
int YesNo_Close(void);
int YesNo_Open(int kind, unsigned char defYes);
int YesNo_SetPromptActive(unsigned char v);
unsigned char YesNo_GetPromptActive(void);
int YesNo_SetChoice(int choice);
void clMnYesNoManager_Free(void);
void clMnYesNoManager_Load(int layer);
}


void YesNo_ShowButtonText(bool show) {
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
        clMnSelNo *r = CastYesNoButtonR(MnTaskManager_Find(task->list.p, 1));
        l->showText = show;
        r->showText = show;
    }
}

void clMnYesNoManager_Draw(void) {
    if (lbl_806D19F8) {
        lbl_806D19F8->Draw();
    }
}

void clMnYesNoManager_Update(void) {
    if (lbl_806D19F8) {
        lbl_806D19F8->Update();
    }
}

int YesNo_IsOpen(void) {
    return MnTaskManager_Find(lbl_806D19F8, 0) != 0;
}

int YesNo_Finish(void) {
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        t->finishState = 1;
        return 1;
    }
    return 0;
}

static inline void CloseButton(clMnYesNoInterface *b) {
    if (b && b->state <= 1) {
        if (b->selected) {
            Tween_Set(b->appear.p, 5, lbl_806DAB20, lbl_806DAB18);
            Tween_Set(b->offX.p, 0xA, lbl_806DAB10, lbl_806DAB10);
            Tween_Set(b->offY.p, 0xA, lbl_806DAB10, lbl_806DAB10);
            TweenI_Set(b->alphaF.p, 0xFF, 0xFF, 0xA);
        } else {
            Tween_Set(b->appear.p, 0xA, lbl_806DAB20, lbl_806DAB10);
        }
        b->state = 2;
    }
}

int YesNo_Close(void) {
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
        clMnSelNo *r = CastYesNoButtonR(MnTaskManager_Find(task->list.p, 1));
        CloseButton(l);
        CloseButton(r);
        ((SceneListImpl *)task->list.p)->Kill(0xA);
        return 1;
    }
    return 0;
}

int YesNo_Open(int kind, unsigned char defYes) {
    if (lbl_806D19F8 == 0) {
        return 0;
    }
    MnTaskManager_Add(lbl_806D19F8, clMnYesNoWindow_Create(kind, defYes, lbl_806D19FC, 0), 0);
    return 1;
}

int YesNo_SetPromptActive(unsigned char v) {
    if (lbl_806D19F8 == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        task->promptActive = v;
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
        if (l) {
            if (l->promptActive != v) {
                if (v) {
                    TweenI_Set(l->fader70.p, 0, 0xFF, 0x14);
                    Tween_Set(l->fader74.p, 0xF, lbl_806DAB34, lbl_806DAB38);
                    Tween_Set(l->fader78.p, 0xF, lbl_806DAB34, lbl_806DAB3C);
                } else {
                    TweenI_Set(l->fader70.p, 0, 0, 1);
                    Tween_Set(l->fader74.p, 1, lbl_806DAB40, lbl_806DAB40);
                    Tween_Set(l->fader78.p, 1, lbl_806DAB40, lbl_806DAB40);
                }
            }
            l->promptActive = v;
        }
        return 1;
    }
    return 0;
}

unsigned char YesNo_GetPromptActive(void) {
    if (lbl_806D19F8 == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        return CastYesNoTask(t)->promptActive;
    }
    return 0;
}

int YesNo_SetChoice(int choice) {
    if (lbl_806D19F8 == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(lbl_806D19F8, 0);
    if (t) {
        CastYesNoTask(t)->choice = choice;
        return 1;
    }
    return 0;
}

void clMnYesNoManager_Free(void) {
    if (lbl_806D19F8) {
        delete lbl_806D19F8;
        lbl_806D19F8 = 0;
    }
    lbl_806D19FC = 0;
    ReleaseResource(0x72E);
    ReleaseResource(0x74C);
    DebugPrintf(lbl_803C2764);
}

void clMnYesNoManager_Load(int layer) {
    DebugPrintf(lbl_803C2780);
    if (lbl_806D19F8 == 0) {
        lbl_806D19F8 = new SceneListImpl;
    }
    lbl_806D19FC = layer;
    PreloadResource(0x72E);
    PreloadResource(0x74C);
}
