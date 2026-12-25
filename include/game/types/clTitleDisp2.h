#ifndef GAME_TYPES_CLTITLEDISP2_H
#define GAME_TYPES_CLTITLEDISP2_H

/*
 * Player title name HUD part @ 0x802529C8..0x80253294 (vtable __vt__12clTitleDisp2).
 *
 * Shows a badge (resource 0xBC7, or 0xBC7 + display buffer in mode 2)
 * followed by one glyph sprite per character of the player's title name.
 * The glyph codes come from laying the name out in a temporary TextManager.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/Vec2.h"


/* FlowScene.h sees the TextManager destructor out of line; the stack
 * TextManager in TitleNameHud_Update emits it. */
inline TextManager::~TextManager() {}

class clRankLog;

extern "C" {
const char *get_title_name_global(clRankLog *log);
char *strncpy(char *dst, const char *src, unsigned long n);
#include "game/clGame.h"
#include "game/SpriteHandle.h"
void ResCtrl_Clear(ResCtrl *ctrl);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
float Tween_GetValue(clCounterInterface *fader);
void DebugPrintf(const char *fmt, ...);
}

#include "game/singleton/RankLog.h"

#include "game/types/clCDispInterface.h"

struct clTitleDisp2 : clCDispInterface {
    /* state: the race HUD panel's steps, as in clCrsDisp */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP = 2,
        STATE_SHOWN = 3,
        STATE_SLIDE_OUT = 4,
        STATE_HIDDEN = 5
    };
    int layer;
    int sprites[24];
    int count;
    int state;
    int title;
    int titleParam;
    int titleName;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> scale;
    char name[0x200];
    float xs[22];
    clTitleDisp2(int layer_);
    ~clTitleDisp2();
    virtual void Update();
    virtual void Draw();
    virtual void SetDelay(int n);
};


#endif
