/*
 * clYokome.cpp, 0x80209FA4..0x8020AA98: the job-runner singleton, clYokome
 * (the clJobRunner debug mode: mode select menu and per-frame timing
 * overlay), clFloatCntScheduler (game/types/clFloatCntScheduler.h), the
 * float/int tween helpers and the decimal digit helpers. One TU: the extab
 * blob follows the address order, so the definitions below run in reverse
 * address order (deferred code generation reverses them).
 */

#include "game/FlowScene.h"

extern "C" {
void *memset(void *dst, int c, unsigned long n);
int sprintf(char *s, const char *format, ...);
unsigned int OSGetTick(void);
void OverlayText(int layer, int x, int y, const char *fmt, ...);
void DeadCounter_Set_ced48(unsigned int v);
void clRom_PurgeAll(void);
void *GetInputManager(void);
}

/* ---- job runner singleton ---- */

#include "game/types/JobRunner.h"

extern "C" JobRunner *g_jobRunner;
extern "C" JobRunner g_jobRunnerStorage;

/* ---- clJobRunner debug mode ---- */

#include "game/types/InputPlayer.h"

extern "C" InputPlayer *InputMgr_GetPlayer(void *mgr, int index);

#include "game/types/clResultType00.h"

/* The scenes the mode select menu starts. */
extern "C" {
clSceneInterface *clMnSystem_Create(void);
clSceneInterface *clItemViewer_Create(void);
}

#include "game/types/JobEntry.h"

#include "game/types/JobRodata.h"

extern "C" {
extern const JobRodata lbl_803C2840;
extern const JobEntry g_yokomeJobs[14];
extern const char lbl_806DABC8[2];
extern const char lbl_806DABCC[8];
}

#define OS_BUS_CLOCK (*(unsigned int *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))

#include "game/types/clJobRunner.h"

class clYokome : public clJobRunner {
public:
    clSceneInterface *task; /* the running scene */
    unsigned int updateStart;
    unsigned int updateEnd;
    unsigned int drawStart;
    unsigned int drawEnd;
    int sel;
    clYokome() : task(0), sel(3) {}
    virtual int Update();
    virtual void Draw();
    virtual ~clYokome();
};

static inline clSceneInterface *CreateJob(int type) {
    switch (type) {
    case 6:
        return clItemViewer_Create();
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        return clMnSystem_Create();
    case 15:
        return new clResultType00;
    default:
        return 0;
    }
}

/* ---- fade keyframe sequence ---- */

#include "game/types/clFloatCntScheduler.h"
#include "game/types/TweenI.h"

extern "C" const float lbl_806DABD8;
extern "C" const float lbl_806DABE8;
extern "C" const float lbl_806DABEC;

/* ---- decimal digit helpers ---- */

extern "C" const float lbl_806DABF0;

/* The three format strings of clYokome::Draw (read through the lbl_803C2840
 * anchor, include/game/types/JobRodata.h) and the pad to the next 8. */
struct YokomeFormats {
    char selectFmt[20];
    char runFmt[20];
    char drawFmt[20];
    int pad;
};

/* Draw reaches these through the anchor only, so keep them from dead-stripping. */
#pragma force_active on
extern "C" {
extern const YokomeFormats kYokomeFormats;
const YokomeFormats kYokomeFormats = {
    "Select ID Number %d",
    "run proc  : %d(us)",
    "draw proc : %d(us)",
    0
};
const unsigned int kYokomeDigitLimits[7] = {
    0x36EE80, 0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA
};
const unsigned int kYokomeDigitUnits[7] = {
    0x927C0, 0xEA60, 0x2710, 0x3E8, 0x64, 0xA, 0x1
};
}
#pragma force_active reset

extern "C" unsigned int RecTime_GetDigit(int pos, float time) {
    unsigned int r = 0;
    unsigned int v;
    int i;

    if ((pos | (6 - pos)) >= 0) {
        v = lbl_806DABF0 * time;
        if (v >= kYokomeDigitLimits[0]) {
            if (pos & ~2) {
                r = 9;
            } else {
                r = 5;
            }
        } else {
            for (i = 0; i <= pos; i++) {
                unsigned int u = kYokomeDigitLimits[i];
                while (v >= u) {
                    v -= u;
                }
            }
            r = v / kYokomeDigitUnits[pos];
        }
    }
    return r;
}

extern "C" unsigned int Fraction_GetDigit(unsigned int value, int pos) {
    unsigned int digit = 0;
    if ((pos & ~3) == 0) {
        unsigned int p = 10;
        int i;
        for (i = 0; i < pos; i++) {
            p = (p << 3) + (p << 1);
        }
        while (value >= p) {
            value -= p;
        }
        digit = ((value << 3) + (value << 1)) / p;
    }
    return digit;
}

void clFloatCntSchedule::Append(int dur, float to) {
    clFloatCntSchedule *tail = this;
    clFloatCntSchedule *n = next.p;
    while (n != 0) {
        tail = n;
        n = n->next.p;
    }
    float from = tail->to;
    tail->next.Reset(new clFloatCntSchedule(dur, from, to));
}

void TweenI::Set(int f, int t, short d) {
    from = f;
    to = t;
    duration = d;
    frame = 0;
    rate = ((t - f) << 16) / d;
}

extern "C" int TweenI_GetValue(TweenI *self) {
    short n = self->duration;
    short t = self->frame;
    int result;

    if (t <= 0) {
        result = self->from;
    } else if (t >= n) {
        result = self->to;
    } else {
        int value = self->rate * t;
        int step = value >> 16;
        value = step + self->from;
        result = value;
    }
    return result;
}

void Tween::Set(float f, float t, short d) {
    from = f;
    to = t;
    duration = d;
    frame = 0;
    rate = (lbl_806DABD8 * (t - f)) / d;
}

extern "C" float Tween_GetValue(const clFloatCounter *self) {
    int t = self->frame;
    int n = self->duration;
    float value;
    if ((short)t <= 0) {
        value = self->x;
    } else if (t >= n) {
        value = self->y;
    } else {
        float step = self->z * t;
        step = self->x + lbl_806DABEC * step;
        value = step;
    }
    return value;
}

clFloatCntScheduler::clFloatCntScheduler(clFloatCntSchedule *h, bool l)
    : clCntSchedulerInterface(l), head(h), cur(head), tween(new Tween(lbl_806DABE8)) {
    Load();
}

bool clFloatCntScheduler::Done() {
    if (!loop) {
        Tween *t = tween.p;
        return t->Done() && cur == 0;
    }
    return false;
}

void clFloatCntScheduler::Update() {
    tween.p->Step();
    if (tween.p->Done()) {
        if (cur != 0) {
            Load();
        } else if (loop) {
            cur = head;
            Load();
        }
    }
}

extern "C" clJobRunner *clYokome_Create(void) {
    return new clYokome;
}

clYokome::~clYokome() {
}

int clYokome::Update() {
    InputPlayer *in;

    updateStart = OSGetTick();
    in = InputMgr_GetPlayer(GetInputManager(), 0);
    if (task == 0) {
        if (in->IsPressed(1) == 1) {
            task = CreateJob(g_yokomeJobs[sel].type);
        } else if (in->IsPressed(0x400) == 1) {
            return -4;
        } else if (in->IsPressed(0x80) == 1) {
            sel = (sel + 1) % 14;
        } else if (in->IsPressed(0x40) == 1) {
            sel = sel > 0 ? sel - 1 : 13;
        }
    } else if (!task->done) {
        task->Update();
    } else {
        if (task != 0) {
            if (task != 0) {
                task->Destroy();
                task = 0;
            }
        }
        clRom_PurgeAll();
    }
    updateEnd = OSGetTick();
    return -2;
}

void clYokome::Draw() {
    const JobRodata *rd = &lbl_803C2840;
    const JobEntry *e;
    int i;
    char buf[0x40];
    unsigned int runUs;
    unsigned int drawUs;

    drawStart = OSGetTick();
    if (task == 0) {
        OverlayText(1, 3, 5, rd->selectFmt, sel);
        OverlayText(1, 3, sel + 7, lbl_806DABC8);
        for (i = 0, e = rd->entries; i < 14; i++, e++) {
            sprintf(buf, lbl_806DABCC, i, e->name);
            OverlayText(1, 5, i + 7, buf);
        }
    } else if (!task->done) {
        task->Draw();
    }
    drawEnd = OSGetTick();
    runUs = OSTicksToMicroseconds(updateEnd - updateStart);
    drawUs = OSTicksToMicroseconds(drawEnd - drawStart);
    DeadCounter_Set_ced48(4);
    OverlayText(1, 5, 0x1C, rd->runFmt, runUs);
    OverlayText(1, 5, 0x1D, rd->drawFmt, drawUs);
    DeadCounter_Set_ced48(7);
}

extern "C" JobRunner *JobRunner_GetInstance(void) {
    if (g_jobRunner == 0) {
        g_jobRunner = &g_jobRunnerStorage;
    }
    return g_jobRunner;
}

extern "C" void JobRunner_Destroy(void) {
    if (g_jobRunner != 0) {
        if (g_jobRunner != 0) {
            memset(&g_jobRunnerStorage, 0, sizeof(JobRunner));
        }
        g_jobRunner = 0;
    }
}
