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

#include "game/clYokome.h"
#include "game/InputButtons.h"
#include "game/types/mem_fns.h"
#include "game/types/str_fns.h"
#include "game/Profiler.h"
#include "game/clRom.h"
#include "game/types/JobRunner.h"
#include "game/types/InputPlayer.h"
#include "game/InputMgr.h"
#include "game/types/clResultType00.h"
#include "game/clMnSystem.h"
#include "game/types/JobEntry.h"
#include "game/clJobRunner.h"
#include "game/ItemViewer.h"
#include "game/speed_curves.h"
#include <dolphin/os.h>

/* ---- job runner singleton ---- */

extern "C" {
JobRunner *g_jobRunner;
/* 32-byte aligned: 0x1C bytes after the pointer. */
JobRunner g_jobRunnerStorage __attribute__((aligned(32)));
}

/* ---- clJobRunner debug mode ---- */


/* .rodata 0x803C2840, the first object of this unit: the speed table every
 * includer of the shared header carries. Nothing here reads it; Draw
 * addresses its strings and the job table from the start of the section. */

/* JobEntry::type, by the names in g_yokomeJobs. */
enum YokomeJob {
    YOKOME_GAME_PARAMETER = 0,
    YOKOME_SCREEN_ADJUST = 1,
    YOKOME_EZ_TITLE = 2,
    YOKOME_PARTICLE = 3,
    YOKOME_UNLISTED_4 = 4,
    YOKOME_MENU = 5,
    YOKOME_ITEM_SETTING = 6,
    YOKOME_CUP_SELECT = 7,
    YOKOME_PERFORMANCE = 8,
    YOKOME_UNLISTED_9 = 9,
    YOKOME_GAME_FONT = 10,
    YOKOME_TEV_SETTING = 11,
    YOKOME_NEW_SPRITE = 12,
    YOKOME_OLD_SPRITE = 13,
    YOKOME_MENU_DISP = 14,
    YOKOME_RESULT_DISP = 15
};

/* The mode select menu: scene type and the name it is listed under. */
enum { YOKOME_JOB_COUNT = 14 };
static const JobEntry g_yokomeJobs[YOKOME_JOB_COUNT] = {
    { YOKOME_MENU_DISP, "Menu Disp" },
    { YOKOME_MENU, "Menu test." },
    { YOKOME_RESULT_DISP, "Result Disp" },
    { YOKOME_ITEM_SETTING, "Item Setting" },
    { YOKOME_CUP_SELECT, "Cup Select Viewer." },
    { YOKOME_TEV_SETTING, "TEV Setting test." },
    { YOKOME_GAME_PARAMETER, "Game parameter." },
    { YOKOME_SCREEN_ADJUST, "Screen Adjust." },
    { YOKOME_GAME_FONT, "GameFont test." },
    { YOKOME_EZ_TITLE, "Ez title." },
    { YOKOME_PARTICLE, "Particle test." },
    { YOKOME_PERFORMANCE, "Performance test." },
    { YOKOME_NEW_SPRITE, "New sprite test." },
    { YOKOME_OLD_SPRITE, "Old sprite sample." }
};

class clYokome : public clJobRunner {
public:
    clSceneInterface *task; /* the running scene */
    unsigned int updateStart;
    unsigned int updateEnd;
    unsigned int drawStart;
    unsigned int drawEnd;
    int sel;
    clYokome() : task(0), sel(3) {} /* starts on "Item Setting" */
    virtual int Update();
    virtual void Draw();
    virtual ~clYokome();
};

/* The scene for a g_yokomeJobs type. Only "Item Setting" and "Result
 * Disp" have their own; every other entry opens the menu system, so
 * most of the list's tests no longer exist in this build. */
static clSceneInterface *CreateJob(int type) {
    switch (type) {
    case YOKOME_ITEM_SETTING:
        return clItemViewer_Create();
    case YOKOME_GAME_PARAMETER:
    case YOKOME_SCREEN_ADJUST:
    case YOKOME_EZ_TITLE:
    case YOKOME_PARTICLE:
    case YOKOME_UNLISTED_4:
    case YOKOME_MENU:
    case YOKOME_CUP_SELECT:
    case YOKOME_PERFORMANCE:
    case YOKOME_UNLISTED_9:
    case YOKOME_GAME_FONT:
    case YOKOME_TEV_SETTING:
    case YOKOME_NEW_SPRITE:
    case YOKOME_OLD_SPRITE:
    case YOKOME_MENU_DISP:
        return clMnSystem_Create();
    case YOKOME_RESULT_DISP:
        return new clResultType00;
    default:
        return 0;
    }
}

clJobRunner *clYokome_Create(void) { return new clYokome; }

clYokome::~clYokome() {}

/* Destroys the scene, if there is one, and clears the pointer. */
static inline void ReleaseScene(clSceneInterface *&s) {
    if (s != 0) {
        s->Destroy();
        s = 0;
    }
}

/* The debug job list ("Select ID Number"): INPUT_DECIDE starts the selected
 * job, INPUT_CANCEL leaves to the debug menu, up and down move the cursor. A
 * finished job is destroyed and the ROM cache purged. Times itself for Draw's
 * readout. */
int clYokome::Update() {
    updateStart = OSGetTick();
    InputPlayer *in = GetInputManager()->GetPlayer(0);
    if (task == 0) {
        if (in->IsPressed(INPUT_DECIDE) == 1) {
            task = CreateJob(g_yokomeJobs[sel].type);
        } else if (in->IsPressed(INPUT_CANCEL) == 1) {
            return FLOWJUMP_MENU;
        } else if (in->IsPressed(INPUT_DOWN) == 1) {
            sel = (sel + 1) % YOKOME_JOB_COUNT;
        } else if (in->IsPressed(INPUT_UP) == 1) {
            sel = sel > 0 ? sel - 1 : YOKOME_JOB_COUNT - 1;
        }
    } else if (!task->done) {
        task->Update();
    } else {
        if (task != 0) {
            ReleaseScene(task);
        }
        clRom_PurgeAll();
    }
    updateEnd = OSGetTick();
    return FLOWJUMP_STAY;
}

/* Lists the jobs with a cursor while none runs, otherwise draws the
 * running one; then the time Update and Draw took, in microseconds. */
void clYokome::Draw() {
    drawStart = OSGetTick();
    if (task == 0) {
        OverlayText(1, 3, 5, "Select ID Number %d", sel);
        OverlayText(1, 3, sel + 7, ">");
        for (int i = 0; i < YOKOME_JOB_COUNT; i++) {
            char buf[0x40];
            sprintf(buf, "%2d. %s", i, g_yokomeJobs[i].name);
            OverlayText(1, 5, i + 7, buf);
        }
    } else if (!task->done) {
        task->Draw();
    }
    drawEnd = OSGetTick();
    unsigned int runUs = OSTicksToMicroseconds(updateEnd - updateStart);
    unsigned int drawUs = OSTicksToMicroseconds(drawEnd - drawStart);
    OverlayText_SetColor(4);
    OverlayText(1, 5, 28, "run proc  : %d(us)", runUs);
    OverlayText(1, 5, 29, "draw proc : %d(us)", drawUs);
    OverlayText_SetColor(7);
}

JobRunner *JobRunner_GetInstance(void) {
    if (g_jobRunner == 0) {
        g_jobRunner = &g_jobRunnerStorage;
    }
    return g_jobRunner;
}

/* The runner lives in static storage: releasing it clears the bytes. */
static void DestroyInstance(JobRunner *inst) {
    if (inst != 0) {
        memset(&g_jobRunnerStorage, 0, sizeof(JobRunner));
    }
}

void JobRunner_Destroy(void) {
    if (g_jobRunner != 0) {
        DestroyInstance(g_jobRunner);
        g_jobRunner = 0;
    }
}
