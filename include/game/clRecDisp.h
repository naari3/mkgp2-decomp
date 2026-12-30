#ifndef GAME_CLRECDISP_H
#define GAME_CLRECDISP_H
#include "game/types/Vec2.h"
#include "game/FlowScene.h"
#include "game/types/DigitPosition.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include <list>
#include "game/types/clCDispInterface.h"

class clRecDisp;

clRecDisp *clRecDisp_Create(int mode, int layer);

/* clRecDisp: the total and lap times of the race HUD (game/clRecDisp.cpp). */

unsigned int RecTime_GetDigit(int pos, float time);
extern "C" {
extern Vec2 g_recDigitOffsets[3][10];
extern const RecPanelPositions g_recDigitPanelPositions[2];
/* Defined in clFloatCntScheduler.cpp, which has no header. */
}
struct DigitPanel {
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
        STATE_POP_GROW = 2,    /* scales to 1.2 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    int layer;
    int sprites[10];
    int state;
    unsigned char isTotal;  /* the panel of the total time */
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clIntCounter> reveal;
    clFloatCounter *tweens;
    float offset, scale, number;
    DigitPosition position;
    DigitPanel(int);
    ~DigitPanel() {
        for(int i=0;i<10;i++) SpriteHandle_Destroy(sprites[i]);
        delete[] tweens;
    }
    void SetPos(const DigitPosition &v) { float a=v.x; float b=v.y; position.x=a; position.y=b; }
    void Update();
    void CopyPosition(const DigitPosition &src);
    void BeginHide();
};
typedef std::auto_ptr<DigitPanel> DigitOwner;
class clRecDisp : public clCDispInterface {
public:
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
        STATE_POP_GROW = 2,    /* scales to 1.2 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    int layer;
    int sprites[4]; /* the labels "lap time" and "total time", then the panel behind each */
    int state;
    int gameMode;  /* g_gameMode when created; not read */
    float offset, scale;
    std::auto_ptr<clFloatCounter> slide;
    int lastLap;
    std::list<float> lapTimes;   /* newest first */
    DigitOwner totalPanel, lapPanels[5];
    clRecDisp(int, int);
    virtual ~clRecDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
    void SetLapTime(int, float);
    void ShowHudSprites(int variant);
};

extern "C" {
extern const DigitPosition g_recSpritePositions[2][4]; /* clRecDisp.cpp */
}

#endif /* GAME_CLRECDISP_H */
