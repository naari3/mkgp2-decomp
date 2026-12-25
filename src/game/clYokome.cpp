/*
 * clYokome.cpp, 0x80209FA4..0x8020A454: the job-runner singleton and clYokome
 * (the clJobRunner debug mode: mode select menu and per-frame timing
 * overlay). The extab blob follows the address order, so the definitions
 * below run in reverse address order (deferred code generation reverses
 * them).
 *
 * .rodata is 0x803C2840..0x803C2DE8: the speed table, the job names and
 * table, then (class data first under deferred generation) the names of
 * clYokome and clJobRunner, then Draw's format strings. The scheduler and
 * digit helpers that used to follow in this file are clFloatCntScheduler.cpp.
 */

#include "game/FlowScene.h"

extern "C" {
/* SDK, C library and sysdolphin functions as this unit calls them: the SDK headers need MSL's <stdarg.h>, which game units do not see, and the sysdolphin ones are declared with other types (docs/open_work.md). */
void *memset(void *dst, int c, unsigned long n);
int sprintf(char *s, const char *format, ...);
unsigned int OSGetTick(void);
#include "game/Profiler.h"
#include "game/clRom.h"
struct InputManager;
}

/* ---- job runner singleton ---- */

#include "game/types/JobRunner.h"

extern "C" {
JobRunner *g_jobRunner;
/* 32-byte aligned: 0x1C bytes after the pointer. */
JobRunner g_jobRunnerStorage __attribute__((aligned(32)));
}

/* ---- clJobRunner debug mode ---- */

#include "game/types/InputPlayer.h"

#include "game/InputMgr.h"

#include "game/types/clResultType00.h"

/* The scenes the mode select menu starts. */
#include "game/ItemViewer.h"
#include "game/clMnSystem.h"

#include "game/types/JobEntry.h"

/* .rodata 0x803C2840, the first object of this unit: the speed table every
 * includer of the shared header carries. Nothing here reads it; Draw
 * addresses its strings and the job table from the start of the section. */
#include "game/speed_curves.h"

/* The mode select menu: scene type and the name it is listed under. */
static const JobEntry g_yokomeJobs[14] = {
    { 14, "Menu Disp" },
    { 5, "Menu test." },
    { 15, "Result Disp" },
    { 6, "Item Setting" },
    { 7, "Cup Select Viewer." },
    { 11, "TEV Setting test." },
    { 0, "Game parameter." },
    { 1, "Screen Adjust." },
    { 10, "GameFont test." },
    { 2, "Ez title." },
    { 3, "Particle test." },
    { 8, "Performance test." },
    { 12, "New sprite test." },
    { 13, "Old sprite sample." }
};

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
    const JobEntry *e;
    int i;
    char buf[0x40];
    unsigned int runUs;
    unsigned int drawUs;

    drawStart = OSGetTick();
    if (task == 0) {
        OverlayText(1, 3, 5, "Select ID Number %d", sel);
        OverlayText(1, 3, sel + 7, ">");
        for (i = 0, e = g_yokomeJobs; i < 14; i++, e++) {
            sprintf(buf, "%2d. %s", i, e->name);
            OverlayText(1, 5, i + 7, buf);
        }
    } else if (!task->done) {
        task->Draw();
    }
    drawEnd = OSGetTick();
    runUs = OSTicksToMicroseconds(updateEnd - updateStart);
    drawUs = OSTicksToMicroseconds(drawEnd - drawStart);
    OverlayText_SetColor(4);
    OverlayText(1, 5, 0x1C, "run proc  : %d(us)", runUs);
    OverlayText(1, 5, 0x1D, "draw proc : %d(us)", drawUs);
    OverlayText_SetColor(7);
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
