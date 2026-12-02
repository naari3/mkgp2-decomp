#ifndef GAME_TYPES_CLTITLEDISP2_H
#define GAME_TYPES_CLTITLEDISP2_H

/*
 * Player title name HUD part @ 0x802529C8..0x80253294 (__vt__9clCGameKP __vt__12clTitleDisp2).
 *
 * Shows a badge (resource 0xBC7, or 0xBC7 + display buffer in mode 2)
 * followed by one glyph sprite per character of the player's title name.
 * The glyph codes come from laying the name out in a temporary TextManager.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/Vec2.h"

#include "game/types/GlyphInfo.h"

/* Stack TextManager built by TexMgr_Init; glyph codes start at +0x24. */
struct GlyphText {
    char pad000[0x24];
    unsigned short glyphs[(0x230 - 0x24) / 2];
    GlyphText();
    ~GlyphText() {}
    TextManager *tm() { return (TextManager *)this; }
};

struct RankLog;

extern "C" {
extern const Vec2 lbl_806DC140;
extern const float lbl_806DC148[2];
extern const float lbl_806DC150[2];
extern const float lbl_806DC158;
extern const float lbl_806DC15C;
extern const float lbl_806DC160;
extern const float lbl_806DC164;
extern const float lbl_806DC168;
extern const char lbl_803F1194[];
extern const GlyphInfo TitleNameHud_nm1_data_804EF1F0[];
extern PlayerData g_playerData;
extern RankLog *lbl_806D10A0;
extern int g_countdownPhase;
extern int g_gameMode;
const char *get_title_name_global(RankLog *log);
char *strncpy(char *dst, const char *src, unsigned long n);
int GetDisplayBufferIndex(void);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void ResCtrl_Clear(ResCtrl *ctrl);
#include "game/types/tween_set_order.h"
void Tween_Set(FlowFader *fader, int frames, float from, float to);
float Tween_GetValue(FlowFader *fader);
void PreloadResource(int id);
void ReleaseResource(int id);
void DebugPrintf(const char *fmt, ...);
}

static inline RankLog *GetRankLog() {
    return lbl_806D10A0 == 0 ? (RankLog *)0 : lbl_806D10A0;
}

#include "game/types/clCDispInterface.h"

struct clTitleDisp2 : clCDispInterface {
    int layer;
    int sprites[24];
    int count;
    int state;
    int title;
    int field78;
    int field7C;
    VHolder<FlowFaderF> slide;
    VHolder<FlowFaderF> scale;
    char name[0x200];
    float xs[22];
    clTitleDisp2(int layer_);
    ~clTitleDisp2();
    virtual void Update();
    virtual void Draw();
    virtual void SetDelay(int n);
};


#endif
