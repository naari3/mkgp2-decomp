#ifndef GAME_TYPES_CLCSSCENEATTRACT_H
#define GAME_TYPES_CLCSSCENEATTRACT_H
#include "game/types/clSceneInterface.h"

/* The page clCSSceneAttract(mode, variant) runs alone (the debug menu's
 * "Atr Test"). */
enum AttractPage {
    ATTRACTPAGE_SALES,    /* the old movie */
    ATTRACTPAGE_SALES2,   /* the movie; variant is the cut, -1 all */
    ATTRACTPAGE_LOGO,     /* variant: which logo */
    ATTRACTPAGE_NAMCAM,   /* the old NamCam page */
    ATTRACTPAGE_NAMCAM2,
    ATTRACTPAGE_PLAYDEMO, /* variant: which demo race */
    ATTRACTPAGE_EXPLAIN   /* how to play */
};

/* The attract scene. Its two constructors build the sequence of parts
 * (clTaskInterface pages) it then steps through. */
class clCSSceneAttract : public clSceneInterface {
public:
    class clTaskInterface {
    public:
        /* Every page counts its own steps up from 0 and parks on 9 when it is
         * finished (IsDone). */
        enum PageState { STATE_DONE = 9 };
        clTaskInterface() {}
        virtual ~clTaskInterface() {}
        virtual void Release() {}
        virtual void Update() {}
        virtual void Draw() {}
        virtual unsigned char IsDone() { return 1; }
    };

    clTaskInterface *scene;
    int index;
    unsigned int kind;
    int loopCount;
    unsigned char firstLoop;
    int course;
    int demoIndex;
    char pad24[4];
    float bannerT;
    int bannerPhase;
    int coinsNeeded;
    unsigned char creditChanged;
    int unused38;        /* written, never read */
    bool rumble;
    int rogoShown;

    clCSSceneAttract(int mode, void *variant);
    clCSSceneAttract();
    virtual ~clCSSceneAttract();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char UpdatePage();
    void DrawPage();
};

#endif /* GAME_TYPES_CLCSSCENEATTRACT_H */
