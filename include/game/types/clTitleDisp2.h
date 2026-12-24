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
extern PlayerData g_playerData;
extern clRankLog *g_rankLog;
extern int g_countdownPhase;
extern int g_gameMode;
const char *get_title_name_global(clRankLog *log);
char *strncpy(char *dst, const char *src, unsigned long n);
#include "game/clGame.h"
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void ResCtrl_Clear(ResCtrl *ctrl);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
float Tween_GetValue(clCounterInterface *fader);
unsigned char PreloadResource(int id);
int ReleaseResource(int id);
void DebugPrintf(const char *fmt, ...);
}

static inline clRankLog *GetRankLog() {
    return g_rankLog == 0 ? (clRankLog *)0 : g_rankLog;
}

#include "game/types/clCDispInterface.h"

struct clTitleDisp2 : clCDispInterface {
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
