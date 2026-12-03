#ifndef GAME_TYPES_CLCSSCENEENDING_H
#define GAME_TYPES_CLCSSCENEENDING_H

/*
 * clCSSceneEnding (RTTI): the ending after the last cup. It runs a short
 * sequence of tasks, one at a time (game/clCSSceneEnding_Update.cpp):
 *   with a card:    clAccoladeTask, clStaffrollTask, clMessageTask;
 *   without a card: clStaffrollTask, then clMessageTask on even endings
 *                   when every cup was cleared in 3rd place or better.
 * The tasks live in game/resultscene/resultscene.cpp, Draw in
 * game/clCSSceneEnding_Draw.cpp.
 *
 * CLCSSCENEENDING_INLINE_CTOR: the inline scene constructor, for the unit
 * that declares g_cupId and DebugPrintf (resultscene_shared.h).
 */
#include "game/types/clSceneInterface.h"
/* The podium is only reached through its base, with the out-of-line
 * destructor, so these units emit no weak copy of it. */
#ifndef GAME_TYPES_CLCSPARTSINERFACE_H
#define CLCSPARTS_EXTERN_DTOR
#endif
#include "game/types/clCSPartsInerface.h"
#include "game/types/ConfettiField.h"
#include "game/types/ResCtrl.h"
#include "game/types/SpriteHolder.h"

struct ResultKartSet;
struct ResultFade;
struct ResultFlakes;

struct clCSSceneEnding : clSceneInterface {
    struct clTaskInterface;
#ifdef CLCSSCENEENDING_INLINE_CTOR
    clCSSceneEnding(int c) {
        cup = c;
        state = 0;
        task = 0;
        g_cupId = 0;
        if (cup < 0 || cup > 5) {
            DebugPrintf("ERROR:csSceneEndeing  EndeingID is outside the range!!\n");
            cup = 0;
        }
    }
#endif
    virtual ~clCSSceneEnding();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    int cup;                /* ending 0..5 */
    int state;              /* index of the running task in the sequence */
    clTaskInterface *task;  /* the running task, 0 between two */
};

struct clCSSceneEnding::clTaskInterface {
    virtual ~clTaskInterface();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsFinished();
};

/* The winner on the podium under falling confetti, then the accolade
 * sprite; fades in from black and out again. */
struct clAccoladeTask : clCSSceneEnding::clTaskInterface {
    clAccoladeTask(int idx);
    virtual ~clAccoladeTask();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsFinished();
    int idx;
    int sound;
    unsigned char soundStarted;
    int stage;              /* 0 fade in .. 5 fade out, 6 done */
    float timer;
    unsigned char drawPending; /* set by Update, cleared by Draw */
    ConfettiField *confetti;
    clCSPartsInerface *platform; /* a clCSPartsPlatform: the podium */
    void *sprite;           /* the accolade sprite */
    ResCtrl dim;            /* black quad that darkens the podium */
    ResCtrl fade;           /* black quad of the fades */
};

/* The staff roll: the names scroll up over the karts driving past, the
 * crossfading pictures and the shooting stars. A button or the pedal fades
 * it out early. */
struct clStaffrollTask : clCSSceneEnding::clTaskInterface {
    clStaffrollTask(int idx);
    virtual ~clStaffrollTask();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsFinished();
    int region;             /* Backup_GetRegion: picks the logo sprites */
    int half;               /* idx / 2: picks the picture set */
    int idx;
    float timer;
    unsigned char drawPending; /* set by Update, cleared by Draw */
    int x18;                /* x18, x20, x24: set by the constructor only */
    float wait;             /* frames since the last picture change */
    int x20;
    float x24;
    float fade;             /* frames of the fade out, negative before it */
    ResultKartSet *karts;
    ResultFade *slides;
    ResultFlakes *flakes;
    ResCtrl backdrop;       /* full-screen quad; recoloured, but Draw never draws it */
    ResCtrl fadeQuad;       /* black quad of the fade out */
};

/* The closing message card, held until a button or the pedal. */
struct clMessageTask : clCSSceneEnding::clTaskInterface {
    clMessageTask(int idx);
    virtual ~clMessageTask();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsFinished();
    int idx;
    int timer;
    int phase;              /* 0 fade in, 1 hold, 2 fade out */
    unsigned char done;
    ResCtrl message;        /* the message picture (0x179F or 0x17A0) */
    SpriteHolder sprite;
};

#endif /* GAME_TYPES_CLCSSCENEENDING_H */
