#ifndef GAME_RACE_DIGITS_PRIVATE_H
#define GAME_RACE_DIGITS_PRIVATE_H
#define GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
#include "game/FlowScene.h"
extern "C++" {
#include <list>
}
extern "C" {
extern int g_gameMode, g_countdownPhase;
extern float g_recDigitOffsets[3][10][2];
#include "game/types/DigitPosition.h"
extern const RecPanelPositions g_recDigitPanelPositions[2];
#include "game/types/DigitMap.h"
extern const DigitMap g_raceDigitMap;
unsigned char PreloadResource(int id);
int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_Destroy(int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteLayer_SetResource(int, int);
void SpriteHandle_SetPos(int, float, float);
void SpriteHandle_SetScale(int, float, float);
#include "game/SpriteHandle.h"
unsigned char IsRaceStarted();
int RecTime_GetDigit(int, float);
}
struct DigitPanel {
    /* state: the race HUD panel's steps (the same in clRecDisp, DigitPanel,
     * clTimDisp and clLapDisp) */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP_GROW = 2,    /* scales to 1.2 */
        STATE_POP_SHRINK = 3,  /* and back to 1.0 */
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,   /* Start's delay ran out */
        STATE_HIDDEN = 6
    };
    int layer;
    int sprites[10];
    int state;
    unsigned char variant;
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
};
typedef std::auto_ptr<DigitPanel> DigitOwner;
struct DigitHudBase {
    virtual void Key();
    virtual ~DigitHudBase();
    int id;
    DigitHudBase():id(-1) {}
};
struct DigitHud : DigitHudBase {
    int layer;
    int sprites[4];
    int state, mode;
    float offset,scale;
    std::auto_ptr<clFloatCounter> slide;
    int pad30;
    std::list<float> list;
    DigitOwner main, others[5];
    DigitHud(int,int);
    virtual void Key();
};
#endif
