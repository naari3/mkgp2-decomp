/*
 * clFlowBtPlease: the flow scene that shows the cup and the player plates
 * before the race starts (0x801D1800..0x801D3480)
 * (nsFlowBtPlease::clPlayerPlate).
 *
 * GC/1.3.2, `-inline deferred`, definitions in reverse address order.
 * The row classes nsMenuUtil::clStringNode / clSpriteNode / clFilterNode are
 * keyed elsewhere here; see docs/notes/rtti_classes.md ("clFlowBtPlease")
 * for the weak tables the original emitted after clPlayerPlate's table.
 */
#include "game/types/PcbSlot.h"
#include "game/types/PlayerData.h"
#include "game/RankingSpriteOwner_private.h"
#include "game/types/clFlowProcess.h"
#include "game/types/pcb_link.h"
#include "game/singleton.h"
#include "game/types/size_t.h"

extern "C" {
extern const float lbl_806D9FA8, lbl_806D9FAC, lbl_806D9FB0, lbl_806D9FB4, lbl_806D9FC0;
extern const float lbl_806D9FC4, lbl_806D9FC8, lbl_806D9FCC, lbl_806D9FD0, lbl_806D9FD4;
extern const float lbl_806D9FD8, lbl_806D9FDC, lbl_806D9FE0, lbl_806D9FE4, lbl_806D9FE8;
extern const float lbl_806D9FF0, lbl_806D9FF4;
extern const float lbl_806DA000, lbl_806DA004, lbl_806DA008;
extern const char lbl_806D9FEC[4];
extern const char lbl_806D9FF8[4];
extern int g_cupId, g_longRoundFlag, g_reverseRoundFlag, g_localPcbRole, g_characterId;
extern unsigned char g_lakituStartAnimDone, lbl_806D1290, g_rendererGateFlag;
extern PlayerData g_playerData;
extern void *g_rankLog;
extern const char lbl_806D9F70[], lbl_806D9F78[], lbl_806D9F80[], lbl_806D9F88[];
extern const char lbl_806D9F90[], lbl_806D9F98[], lbl_806D9FA0[];

void SpriteAnim_Draw(RankingSprite *);
void SpriteHandle_DrawAllLayersThunk2(void);
void SprSlot_ClearAll(void);
void Sprite_AdvanceAnim(RankingSprite *, float);
void SetSyncTarget(int);
unsigned char IsSyncReached();
void FlowCoinDisplay_Show(int);
void SetTimerModeEnabled(int);
void SyncSlot_ApplyCourseChoice();
void LObjList_Destroy(void *, int);
void CObj_LoadIntoGX(void *, const float *);
void CObj_ApplyViewport(void *, const float *);
void SetupBgSprites(unsigned char);
short Course_GetPreviewAnimId(int, int, int);
short Cup_GetPanelSpriteId(int);
int Sprite_SetAnimParam(RankingSprite *, short key, const short value);
const char *Course_GetName(int, int, int);
void TexMgr_SetTextureW(void *, const char *, ...);
unsigned char IsCardValid();
unsigned char FaceEffect_IsSlotActive(int);
const char *get_title_name(void *, int, int, int, int);
unsigned char *PcbSlot_GetByIndex(int);
void SpriteAnim_SetFlag(RankingSprite *, int);
unsigned char SpriteAnim_Sample(RankingSprite *, int, void *);
int GetDisplayBufferIndex();
short FaceEffect_GetEmblemId(int);
int FaceEffect_GetEmblemRes(int);
void RenderObj_ItemStateMachine_Timed(RankingDriver *, int, float, float);
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, void *, int);
void LObjList_ApplyForCObj(void *);
void KartDriver_RenderTimed(RankingDriver *, int, int);
void SpriteHandle_DrawOnce(ResCtrl *, int);
void ResCtrl_Clear(ResCtrl *);
}
struct RankingWorld;
extern "C" {
void SetCourseScene3D(RankingWorld *);
void CObj_DebugVizPathFlush(RankingWorld *);
}

struct RankingWorld {
    RankingWorld(const char *);
    virtual ~RankingWorld();
    virtual unsigned char Begin();
    virtual void End();
    char data[0x3080];
};
struct RankingLights {
    char data[0x28];
    RankingLights(const char *, int);
    ~RankingLights();
};

namespace nsMenuUtil {
/* Defined in game/clCSPartsTARanking.cpp (key function Update). */
class clMenuNode {
public:
    clMenuNode(RankingSprite *p, int frames) : sprite(p), delay(frames), active(0), mode(0) {
        tracks[0].active = 0; tracks[1].active = 0; tracks[2].active = 0;
        tracks[3].active = 0; tracks[4].active = 0;
    }
    virtual ~clMenuNode() { Sprite_Destroy(sprite, 1); }
    virtual void Update();
    virtual void Draw();
    RankingSprite *sprite;
    int delay;
    RankingTween tracks[5];
    unsigned char active, mode;
    char pad86[2];
};

/* One line of text. */
class clStringNode : public clMenuNode {
public:
    clStringNode(const char *str) : clMenuNode(0, 20), text() {
        tracks[3].from = lbl_806D9FC8;
        tracks[3].to = lbl_806D9FC8;
        tracks[3].speed = lbl_806D9FAC;
        tracks[3].time = lbl_806D9FA8;
        tracks[3].value = lbl_806D9FC8;
        tracks[3].active = 1;
        tracks[4].from = lbl_806D9FD0;
        tracks[4].to = lbl_806D9FD0;
        tracks[4].speed = lbl_806D9FAC;
        tracks[4].time = lbl_806D9FA8;
        tracks[4].value = lbl_806D9FD0;
        tracks[4].active = 1;
        text.font = 1;
        TexMgr_SetAlign(&text, 1);
        TexMgr_SetTextureW(&text, str);
        TexMgr_ApplyAlign(&text);
        red = 255; green = 255; blue = 255;
        scale = lbl_806D9FAC;
        layer = 7;
    }
    virtual ~clStringNode();
    virtual void Draw();
    TextManager text;
    int layer;
    unsigned char red, green, blue;
    char pad2BF;
    float scale;
};

/* One resource label. */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(short id, float y) : clMenuNode(0, 20), resource(id), layer(7), flag(0) {
        tracks[3].from = lbl_806D9FC8;
        tracks[3].to = lbl_806D9FC8;
        tracks[3].speed = lbl_806D9FAC;
        tracks[3].time = lbl_806D9FA8;
        tracks[3].value = lbl_806D9FC8;
        tracks[3].active = 1;
        tracks[4].from = y;
        tracks[4].to = y;
        tracks[4].speed = lbl_806D9FAC;
        tracks[4].time = lbl_806D9FA8;
        tracks[4].value = y;
        tracks[4].active = 1;
    }
    virtual ~clSpriteNode();
    virtual void Draw();
    short resource;
    short pad8A;
    int layer;
    unsigned char flag;
};

/* A full-screen colour filter. */
class clFilterNode : public clMenuNode {
public:
    clFilterNode(int frames = 0, unsigned char r_ = 0, unsigned char g_ = 0, unsigned char b_ = 0, int layer_ = 7)
        : clMenuNode(0, frames), r(r_), g(g_), b(b_), layer(layer_) {}
    virtual ~clFilterNode();
    virtual void Draw();
    unsigned char r, g, b;
    char pad8B;
    int layer;
};
}

struct RankingPlateText {
    char data[0x230];
    RankingPlateText();
    ~RankingPlateText() {}
    TextManager *tm() { return (TextManager *)this; }
};

namespace nsFlowBtPlease {
/* One player's name plate with the driver model. */
class clPlayerPlate : public nsMenuUtil::clMenuNode {
public:
    clPlayerPlate(int frames, float fromX, float toX, float panelY,
                  int position, int screen, int character, unsigned char variant,
                  int unused, const char *name, int number, const char *detail, int label,
                  RankingWorld *scene_, RankingLights *lights_);
    virtual void Update();
    virtual void Draw();
    const RankingPlacement *placement;
    RankingSpriteSlot back, front, mark;
    RankingDriverSlot driver;
    float from, to, speed, time, value;
    RankingWorld *scene;
    RankingLights *lights;
    Mtx matrix;
    float y;
    short resource;
    unsigned char hideMark;
    char padEF;
    RankingPlateText text0, text1, text2;
    float labelPos[4][2];
    unsigned char alternate;
    char pad7A1;
    short labelA, labelB;
    unsigned char labelVariant;
};
}

struct RankingFlowNode {
    RankingFlowNode *prev, *next;
    nsMenuUtil::clMenuNode *entry;
};
struct RankingFlowIter {
    RankingFlowNode *node;
    RankingFlowIter() {}
    RankingFlowIter(RankingFlowNode *n) : node(n) {}
    RankingFlowIter(const RankingFlowIter &it) : node(it.node) {}
};
struct RankingFlowList;
extern "C" {
RankingFlowIter DoublyLinkedList_PushBefore(RankingFlowList *, const RankingFlowIter *, nsMenuUtil::clMenuNode *const *);
RankingFlowIter DoublyLinkedList_EraseRange(RankingFlowList *, const RankingFlowIter &, const RankingFlowIter &);
}
struct RankingFlowList {
    int count;
    RankingFlowNode *last, *first;
    RankingFlowList();
    ~RankingFlowList() {
        if (this) {
            if (this) {
                RankingFlowNode *end = End();
                DoublyLinkedList_EraseRange(this, RankingFlowIter(end->next), RankingFlowIter(end));
            }
        }
    }
    RankingFlowNode *End() { return (RankingFlowNode *)&last; }
};

class clFlowBtPlease : public clFlowProcess {
public:
    clFlowBtPlease();
    virtual ~clFlowBtPlease();
    virtual int Update();
    virtual void Draw();
    int state;
    RankingFlowList list;
    nsFlowBtPlease::clPlayerPlate *players[4];
    RankingWorld *world;
    RankingLights *lights;
    int count, delay, timer;
    unsigned char phase;
};

/* Ranking curve samples, character names, panel placements and animation IDs. */
extern "C" const float lbl_8039BF88[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f,
};
/* Character names for the ranking board: katakana and full-width roman
 * (Shift-JIS). The short ones (MARIO, WARIO, ...) are .sdata2 strings. */
static const char nameLuigiKana[12] = "\x83\x8B\x83\x43\x81\x5B\x83\x57";
static const char nameKinopioKana[12] = "\x83\x4C\x83\x6D\x83\x73\x83\x49";
static const char nameDonkeyKana[12] = "\x83\x68\x83\x93\x83\x4C\x81\x5B";
static const char nameYoshiKana[12] = "\x83\x88\x83\x62\x83\x56\x81\x5B";
static const char namePacmanKana[12] = "\x83\x70\x83\x62\x83\x4E\x83\x7D\x83\x93";
static const char nameMsPacmanKana[12] = "\x83\x7E\x83\x59\x83\x70\x83\x62\x83\x4E";
static const char nameAkabeiKana[12] = "\x83\x41\x83\x4A\x83\x78\x83\x43";
static const char nameWaluigiKana[12] = "\x83\x8F\x83\x8B\x83\x43\x81\x5B\x83\x57";
static const char nameMametchiKana[12] = "\x82\xDC\x82\xDF\x82\xC1\x82\xBF";
static const char nameMarioRoman[12] = "\x82\x6C\x82\x60\x82\x71\x82\x68\x82\x6E";
static const char nameLuigiRoman[12] = "\x82\x6B\x82\x74\x82\x68\x82\x66\x82\x68";
static const char nameWarioRoman[12] = "\x82\x76\x82\x60\x82\x71\x82\x68\x82\x6E";
static const char namePeachRoman[12] = "\x82\x6F\x82\x64\x82\x60\x82\x62\x82\x67";
static const char nameKingRoman[12] = "\x82\x6A\x82\x68\x82\x6D\x82\x66";
static const char nameToadRoman[12] = "\x82\x73\x82\x6E\x82\x60\x82\x63";
static const char nameYoshiRoman[12] = "\x82\x78\x82\x6E\x82\x72\x82\x67\x82\x68";
static const char nameMsPacmanRoman[12] = "\x82\x6C\x82\x93\x81\x44\x82\x6F";
static const char nameWaluigiRoman[12] = "\x82\x76\x82\x60\x82\x6B\x82\x74";
static const char nameMametchiRoman[12] = "\x82\x6C\x82\x60\x82\x6C\x82\x64";
static const char rankingEmptyName[12] = "";
static const RankingPlacement rankingPlacements[4] = {
    { -8.2f, 1.5f, 3.0f, -34.2f, 1.5f, 3.0f, 20.0f, -20.0f },
    { 14.5f, 1.5f, 3.0f, 48.5f, 1.5f, 3.0f, 20.0f, -40.0f },
    { -8.2f, -10.0f, 3.0f, -34.2f, -10.0f, 3.0f, 10.0f, -20.0f },
    { 14.5f, -10.0f, 3.0f, 48.5f, -10.0f, 3.0f, 10.0f, -40.0f },
};
static const short rankingScreenParams[4][3] = {
    { 6896, 6900, 3108 },
    { 6897, 6901, 3109 },
    { 6898, 6902, 3110 },
    { 6899, 6903, 3111 },
};
static const short rankingLabels[24] = { 3122, 3123, 3132, 3126, 3134, 3131, 3133, 3127, 3124, 3130, 3128, 3125, 3129, 0, 3135, 3136, 3137, 3138, 3139, 3140, 3141, 3142, 3143, 3144 };
static const short rankingResources[15] = { 3145, 3146, 3147, 3148, 3153, 3154, 3155, 3156, 3161, 3162, 3163, 3164, 3166, 3169, 3170 };

static const float rankingMirrorX[16] = {
    450.0f, 440.0f, 445.0f, 440.0f, 450.0f, 445.0f, 450.0f, 450.0f,
    450.0f, 450.0f, 470.0f, 470.0f, 450.0f, 450.0f, 450.0f, 470.0f
};
/* Indexed by character; RankingCharacterName shows the katakana row when
 * isJapanese() returns 0. */
static const char *characterNamesKana[13] = {
    lbl_806D9F70, nameLuigiKana, lbl_806D9F78, lbl_806D9F80,
    lbl_806D9F88, nameKinopioKana, nameDonkeyKana, nameYoshiKana,
    namePacmanKana, nameMsPacmanKana, nameAkabeiKana, nameWaluigiKana,
    nameMametchiKana
};
static const char *characterNamesRoman[13] = {
    nameMarioRoman, nameLuigiRoman, nameWarioRoman, namePeachRoman,
    nameKingRoman, nameToadRoman, lbl_806D9F90, nameYoshiRoman,
    lbl_806D9F98, nameMsPacmanRoman, lbl_806D9FA0, nameWaluigiRoman,
    nameMametchiRoman
};


#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
static inline const char *RankingCharacterName(int character) {
    if (isJapanese() == 0) return characterNamesKana[character];
    return characterNamesRoman[character];
}
static inline int RankingNameOffset(void) {
    if (isJapanese() == 0) return 12;
    return -6;
}
C_REGION_END
#pragma cplusplus reset

enum RankingDriverMode { RankingDriverNormal, RankingDriverAlternate = 2 };

struct RankingNodeInfo {
    float x, y;
    char rest[0x28];
};

static inline RankingFlowIter RankingInsertAt(RankingFlowList *list, const RankingFlowIter &last, nsMenuUtil::clMenuNode *const &entry) {
    return DoublyLinkedList_PushBefore(list, &last, &entry);
}
static inline void RankingAdd(RankingFlowList *list, nsMenuUtil::clMenuNode *const &entry) {
    RankingInsertAt(list, RankingFlowIter(list->End()), entry);
}
static inline void RankingInsertFade(RankingFlowList *list, RankingFlowNode *end, nsMenuUtil::clMenuNode *const &fade) {
    RankingInsertAt(list, RankingFlowIter(end), fade);
}
static inline bool operator!=(const RankingFlowIter &a, const RankingFlowIter &b) {
    return a.node != b.node;
}
static inline RankingFlowIter &operator++(RankingFlowIter &it) {
    it.node = it.node->next;
    return it;
}
static inline void SetTrack(RankingTween *t, float from, float to, float speed) {
    t->from = from; t->to = to; t->speed = speed; t->time = lbl_806D9FA8; t->value = from; t->active = 1;
}
static inline void RankingStartFade(nsMenuUtil::clMenuNode *p) {
    p->tracks[0].from = lbl_806D9FA8;
    p->tracks[0].to = lbl_806D9FAC;
    p->tracks[0].speed = lbl_806D9FB0;
    p->tracks[0].time = lbl_806D9FA8;
    p->tracks[0].value = lbl_806D9FA8;
    p->tracks[0].active = 1;
}
static inline void *RankingTitleSource() {
    return SINGLETON_INSTANCE(g_rankLog);
}
static inline bool RankingIsLongRound() {
    return g_longRoundFlag != 0;
}
static inline float RankingPlacementY(const RankingPlacement *p) { return p->y; }
static inline float RankingPlacementZ(const RankingPlacement *p) { return p->z; }

union RankingPcbSlot { unsigned int flags; unsigned char bytes[4]; };
static inline RankingFlowIter RankingAdvanceFlow(RankingFlowList *list) {
    RankingFlowIter end(list->End());
    for (RankingFlowIter node(list->first); node != end; ++node) {
        nsMenuUtil::clMenuNode *entry = node.node->entry;
        if (entry->delay > 0) {
            --entry->delay;
        } else {
            if (entry->delay <= 0) entry->active = 1;
            for (int j = 0; j < 5; ++j) {
                RankingTween *track = &entry->tracks[j];
                if (track->active == 1) {
                    track->value = track->from * (lbl_806D9FAC - track->time) + track->to * track->time;
                    track->time += track->speed;
                    if (track->time > lbl_806D9FAC) track->time = lbl_806D9FAC;
                }
            }
            entry->Update();
            if (entry->sprite) {
                if (entry->tracks[0].active == 1) entry->sprite->alpha = entry->tracks[0].value;
                if (entry->tracks[1].active == 1) entry->sprite->sx = entry->tracks[1].value;
                if (entry->tracks[2].active == 1) entry->sprite->sy = entry->tracks[2].value;
                if (entry->tracks[3].active == 1) entry->sprite->x = entry->tracks[3].value;
                if (entry->tracks[4].active == 1) entry->sprite->y = entry->tracks[4].value;
                Sprite_AdvanceAnim(entry->sprite, lbl_806D9FC0);
            }
        }
    }
    return end;
}

static inline void UpdateRankingTransform(nsFlowBtPlease::clPlayerPlate *self) {
    Mtx scale, rotate, translate;
    self->value = self->from * (1.0f - self->time) + self->to * self->time;
    self->time += self->speed;
    if (self->time > 1.0f) self->time = 1.0f;
    PSMTXScale(scale, 0.45f, 0.45f, 0.45f);
    PSMTXTrans(translate, self->value, RankingPlacementY(self->placement), RankingPlacementZ(self->placement));
    PSMTXIdentity(self->matrix);
    PSMTXConcat(scale, self->matrix, self->matrix);
    PSMTXRotRad(rotate, 'x', 0.017453292f * self->placement->rx);
    PSMTXConcat(rotate, self->matrix, self->matrix);
    PSMTXRotRad(rotate, 'y', 0.017453292f * self->placement->ry);
    PSMTXConcat(rotate, self->matrix, self->matrix);
    PSMTXConcat(translate, self->matrix, self->matrix);
    RenderObj_ItemStateMachine_Timed(self->driver.p, 0, 0.0f, 0.0f);
}


/* ---- definitions, highest address first (-inline deferred) ---- */
/* clPlayerPlate has no key function (Update and Draw are inline, its
 * destructor is implicit), so its __vt__9clCGameKP is emitted where the constructor
 * first uses it and the three virtuals are generated right after it. The
 * implicit destructor goes to the .text of RankingSpriteOwner_private.h
 * (-sym on), after RankingTween's constructor (0x801D3354, 0x801D3364). */

inline void nsFlowBtPlease::clPlayerPlate::Draw() {
    clPlayerPlate *self = this;
    SpriteAnim_Draw(self->back.p);
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    void *draw = TextRenderer_GetInstance();
    TextRenderer_Draw(draw, self->text0.tm(), 7);
    TextRenderer_Draw(draw, self->text2.tm(), 7);
    TextRenderer_Draw(draw, self->text1.tm(), 7);
    SetCourseScene3D(self->scene);
    if (self->scene->Begin()) {
        LObjList_ApplyForCObj(self->lights);
        CObj_DebugVizPathFlush(self->scene);
        KartDriver_RenderTimed(self->driver.p, 0, 1);
        self->scene->End();
        SetCourseScene3D(0);
    }
    ResCtrl ctrl;
    ctrl.resId = self->resource;
    ctrl.Show(self->labelPos[3][0] + self->tracks[3].value,
              self->y + self->labelPos[3][1], 1.0f);
    if (self->alternate == 0) ctrl.SetScaleXY(0.45410156f, 0.4947917f);
    SpriteHandle_DrawOnce(&ctrl, 6);
    if (self->labelB >= 0) {
        ResCtrl_Clear(&ctrl);
        ctrl.resId = self->labelB;
        ctrl.Show(self->labelPos[3][0] + self->tracks[3].value,
                  self->y + self->labelPos[3][1], 1.0f);
        ctrl.SetScaleXY(0.6888889f, 0.6972477f);
        SpriteHandle_DrawOnce(&ctrl, 6);
    }
    if (self->labelA >= 0) {
        ResCtrl_Clear(&ctrl);
        ctrl.resId = self->labelA;
        float offset = 0.0f;
        if (self->labelVariant == 0) offset = 6.8888893f;
        ctrl.Show(self->labelPos[3][0] + self->tracks[3].value,
                  (self->y + self->labelPos[3][1]) - offset, 1.0f);
        ctrl.SetScale(0.6888889f);
        SpriteHandle_DrawOnce(&ctrl, 6);
    }
    SpriteAnim_Draw(self->front.p);
    if (self->hideMark != 1) SpriteAnim_Draw(self->mark.p);
}

inline void nsFlowBtPlease::clPlayerPlate::Update() {
    clPlayerPlate *self = this;
    float x = self->tracks[3].value;
    self->back.p->SetPos(x, self->y);
    self->front.p->SetPos(x, self->y);
    self->mark.p->SetPos(72.0f + x, self->y - 38.0f);
    TexMgr_SetPos(self->text0.tm(), x + self->labelPos[0][0], self->y + self->labelPos[0][1]);
    TexMgr_SetPos(self->text2.tm(), x + self->labelPos[1][0], self->y + self->labelPos[1][1]);
    TexMgr_SetPos(self->text1.tm(), x + self->labelPos[2][0], self->y + self->labelPos[2][1]);
    TexMgr_ApplyAlign(self->text0.tm());
    TexMgr_ApplyAlign(self->text2.tm());
    TexMgr_ApplyAlign(self->text1.tm());
    Sprite_AdvanceAnim(self->back.p, 0.0165f);
    Sprite_AdvanceAnim(self->front.p, 0.0165f);
    Sprite_AdvanceAnim(self->mark.p, 0.0165f);
    UpdateRankingTransform(self);
}

nsFlowBtPlease::clPlayerPlate::clPlayerPlate(int frames, float fromX, float toX, float panelY,
        int position, int screen, int character, unsigned char variant, int unused,
        const char *name, int number, const char *detail, int label, RankingWorld *scene_, RankingLights *lights_)
    : nsMenuUtil::clMenuNode(0, frames),
      placement(&rankingPlacements[position]),
      back(new RankingSprite(0x1E1, 1, 0)), front(new RankingSprite(0x1E0, 1, 0)),
      mark(new RankingSprite(0xCA, 1, 0)),
      driver(new RankingDriver(6, character, matrix, 0, 0, variant == 1 ? RankingDriverAlternate : RankingDriverNormal)),
      speed(lbl_806D9FA8), time(lbl_806D9FA8), scene(scene_), lights(lights_), y(panelY), hideMark(0) {
    alternate = 0;
    labelVariant = 0;
    tracks[3].from = fromX;
    tracks[3].to = toX;
    tracks[3].speed = lbl_806D9FF0;
    tracks[3].time = lbl_806D9FA8;
    tracks[3].value = fromX;
    tracks[3].active = 1;
    SpriteAnim_SetFlag(mark.p, 1);
    mark.p->layer = 7;
    front.p->SetPos(lbl_806D9FA8, lbl_806D9FA8);
    TexMgr_SetTextureW(&text0, name);
    RankingNodeInfo pos;
    SpriteAnim_Sample(front.p, 0x1ECD, &pos);
    labelPos[0][0] = pos.x;
    labelPos[0][1] = pos.y;
    TexMgr_SetPos(text0.tm(), pos.x, pos.y);
    Sprite_SetAnimParam(front.p, 0x1ECD, 0x1ECD);
    Sprite_SetAnimParam(front.p, 0x1ECF, 0x1ECD);
    Sprite_SetAnimParam(front.p, 0x1ED1, 0x1ECD);
    Sprite_SetAnimParam(front.p, 0x1ED3, 0x1ECD);
    Sprite_SetAnimParam(front.p, 0x1ED5, 0x1ECD);
    TexMgr_SetTextureW(&text2, detail);
    *(float *)(text2.data + 0x22C) = lbl_806D9FF4;
    SpriteAnim_Sample(front.p, 0x1ED7, &pos);
    labelPos[1][0] = pos.x;
    labelPos[1][1] = pos.y;
    TexMgr_SetPos(text2.tm(), pos.x, pos.y);
    Sprite_SetAnimParam(front.p, 0x1ED7, 0x1ECD);
    TexMgr_SetAlign(text1.tm(), 0);
    TexMgr_SetTexture(text1.tm(), lbl_806D9FF8, number);
    SpriteAnim_Sample(front.p, 0x1ED9, &pos);
    int dx = RankingNameOffset();
    labelPos[2][0] = pos.x + dx;
    labelPos[2][1] = pos.y;
    TexMgr_SetPos(text1.tm(), pos.x, pos.y);
    Sprite_SetAnimParam(front.p, 0x1ED9, 0x1ECD);
    TexMgr_SetAlign(text1.tm(), 2);
    SpriteAnim_Sample(front.p, 0xC24, &pos);
    labelPos[3][0] = pos.x;
    labelPos[3][1] = pos.y;
    const short (*params)[3] = rankingScreenParams;
    Sprite_SetAnimParam(back.p, 0x1AF0, params[screen][0]);
    Sprite_SetAnimParam(front.p, 0x1AF4, params[screen][1]);
    if (screen == GetDisplayBufferIndex()) Sprite_SetAnimParam(front.p, 0x1AFD, (short)(screen + 0x1AFD));
    else Sprite_SetAnimParam(front.p, 0x1AFD, 0x1ECD);
    labelA = -1;
    if (label == -1) {
        Sprite_SetAnimParam(front.p, 0xC32, 0x1ECD);
    } else if (label == 0) {
        Sprite_SetAnimParam(front.p, 0xC32, 0x1ECD);
        labelA = rankingLabels[character];
    } else {
        Sprite_SetAnimParam(front.p, 0xC32, 0x1ECD);
        labelA = FaceEffect_GetEmblemId(label - 1);
        labelVariant = 1;
    }
    if (label >= 0) {
        resource = screen + 0x2B00;
        Sprite_SetAnimParam(front.p, 0xC24, 0x1ECD);
        labelB = FaceEffect_GetEmblemRes(screen);
    } else {
        alternate = 1;
        resource = rankingResources[character];
        RankingSprite *sprite = front.p;
        short anim = FaceEffect_GetEmblemRes(screen);
        Sprite_SetAnimParam(sprite, 0xC24, anim);
        labelB = -1;
    }
    back.p->SetPos(lbl_806DA000, lbl_806D9FA8);
    front.p->SetPos(lbl_806DA000, lbl_806D9FA8);
    front.p->layer = 7;
    float initial;
    float destination;
    destination = placement->x;
    initial = placement->start;
    from = initial;
    to = destination;
    speed = lbl_806D9FAC / frames;
    time = lbl_806D9FA8;
    value = initial;
    value = from * (lbl_806D9FAC - time) + to * time;
    time += speed;
    if (time > lbl_806D9FAC) time = lbl_806D9FAC;
    Mtx translate, rotate, scale;
    PSMTXScale(scale, lbl_806DA004, lbl_806DA004, lbl_806DA004);
    PSMTXTrans(translate, value, RankingPlacementY(placement), RankingPlacementZ(placement));
    PSMTXIdentity(matrix);
    PSMTXConcat(scale, matrix, matrix);
    PSMTXRotRad(rotate, 'x', lbl_806DA008 * placement->rx);
    PSMTXConcat(rotate, matrix, matrix);
    PSMTXRotRad(rotate, 'y', lbl_806DA008 * placement->ry);
    PSMTXConcat(rotate, matrix, matrix);
    PSMTXConcat(translate, matrix, matrix);
    RenderObj_ItemStateMachine_Timed(driver.p, 0, lbl_806D9FA8, lbl_806D9FA8);
}

clFlowBtPlease::clFlowBtPlease() {
    world = new RankingWorld("cone.dat");
    lights = new RankingLights("cone.dat", 0);
    count = 0;
    delay = 300;
    timer = 0;
    phase = 0;
    float pos[3];
    pos[0] = lbl_806D9FA8; pos[1] = lbl_806D9FA8; pos[2] = lbl_806D9FC4;
    CObj_LoadIntoGX(world, pos);
    pos[0] = lbl_806D9FA8; pos[1] = lbl_806D9FA8; pos[2] = lbl_806D9FA8;
    CObj_ApplyViewport(world, pos);
    SetSyncTarget(0x27);
    SetupBgSprites(0);
    state = -1;
    RankingSprite *sprite = new RankingSprite(0x14F, 1, 0);
    bool longRound = RankingIsLongRound();
    Sprite_SetAnimParam(sprite, 0xA9C, Course_GetPreviewAnimId(g_cupId, longRound, 0));
    Sprite_SetAnimParam(sprite, 0xA9D, Course_GetPreviewAnimId(g_cupId, longRound, 1));
    sprite->x = lbl_806D9FC8;
    sprite->y = lbl_806D9FCC;
    sprite->layer = 0;
    RankingAdd(&list, new nsMenuUtil::clMenuNode(sprite, 0));
    nsMenuUtil::clMenuNode *entry;
    if (g_reverseRoundFlag == 1) {
        RankingSprite *mirror = new RankingSprite(0x9E, 1, rankingMirrorX[(g_cupId-1)*2+g_longRoundFlag],
            lbl_806D9FD0, lbl_806D9FAC, lbl_806D9FAC, lbl_806D9FA8, lbl_806D9FAC);
        mirror->layer = 6;
        entry = new nsMenuUtil::clMenuNode(mirror, 20);
        SetTrack(&entry->tracks[0], lbl_806D9FA8, lbl_806D9FAC, lbl_806D9FD4);
        RankingAdd(&list, entry);
    }
    entry = new nsMenuUtil::clSpriteNode(Cup_GetPanelSpriteId(g_cupId), lbl_806D9FD8);
    SetTrack(&entry->tracks[0], lbl_806D9FA8, lbl_806D9FAC, lbl_806D9FD4);
    RankingAdd(&list, entry);
    entry = new nsMenuUtil::clSpriteNode(0x17AE, lbl_806D9FDC);
    SetTrack(&entry->tracks[1], lbl_806D9FA8, lbl_806D9FE0, lbl_806D9FE4);
    nsMenuUtil::clMenuNode *trackOwner = entry;
    SetTrack(&trackOwner->tracks[2], lbl_806D9FAC, lbl_806D9FAC, lbl_806D9FAC);
    trackOwner = entry;
    SetTrack(&trackOwner->tracks[0], lbl_806D9FA8, lbl_806D9FAC, lbl_806D9FD4);
    RankingAdd(&list, entry);
    nsMenuUtil::clStringNode *text = new nsMenuUtil::clStringNode(Course_GetName(g_cupId, g_longRoundFlag, -1));
    text->layer = 5;
    RankingAdd(&list, text);
    entry = new nsMenuUtil::clFilterNode(10, 60, 40, 10, 1);
    SetTrack(&entry->tracks[0], lbl_806D9FA8, lbl_806D9FE8, lbl_806D9FD4);
    RankingAdd(&list, entry);
    for (int i = 0; i < 4; ++i) {
        players[i] = 0;
        unsigned char *slot = PcbSlot_GetByIndex(i);
        if ((int)((slot[0] >> 4) & 7) == g_localPcbRole) {
            int character = ((PcbSlot *)slot)->character;
            const char *name = RankingCharacterName(character);
            if ((slot[3] >> 7) & 1) name = (const char *)((PcbSlot *)slot)->name;
            int number = ((PcbSlot *)slot)->number;
            void *titleSource = RankingTitleSource();
            const char *title = get_title_name(titleSource, ((PcbSlot *)slot)->title[0], ((PcbSlot *)slot)->title[1], ((PcbSlot *)slot)->character, ((PcbSlot *)slot)->title[2]);
            if (!IsCardValid()) title = lbl_806D9FEC;
            nsFlowBtPlease::clPlayerPlate *plate = new nsFlowBtPlease::clPlayerPlate(
                15, (float)((count & 1) == 0 ? -146 : 768), (float)((count & 1) == 0 ? 174 : 466),
                (float)(count / 2 == 0 ? 206 : 346), count,
                ((PcbSlot *)slot)->screen,
                ((PcbSlot *)slot)->character, ((unsigned int)((PcbSlot *)slot)->variant >= 2 ? 1 : 0) != 0,
                ((PcbSlot *)slot)->plateArg8,
                name, number, title,
                !FaceEffect_IsSlotActive(i) ? -1 : ((PcbSlot *)slot)->label,
                world, lights);
            players[i] = plate;
            RankingAdd(&list, plate);
            ++count;
        }
    }
}

clFlowBtPlease::~clFlowBtPlease() {
    RankingFlowIter end(list.End());
    for (RankingFlowIter it(list.first); it != end; ++it) {
        delete it.node->entry;
    }
    delete world;
    delete lights;
}

int clFlowBtPlease::Update() {
    clFlowBtPlease *self = this;
    int i;
    for (i = 0; i < 4; ++i) {
        RankingPcbSlot *slot = (RankingPcbSlot *)PcbSlot_GetByIndex(i);
        if ((int)((slot->bytes[0] >> 4) & 7) == g_localPcbRole &&
            (PCB_HDR_SCENE(slot->flags) == 0x27 || PCB_HDR_SCENE(slot->flags) == 0x28)) {
            if (self->players[i]) self->players[i]->hideMark = 1;
        }
    }
    RankingFlowIter end = RankingAdvanceFlow(&self->list);
    if (self->phase == 0) {
        if (self->delay-- > 0) return -1;
        SetSyncTarget(0x28);
        ++self->timer;
        if (IsSyncReached() && self->phase == 0) {
            self->phase = 1;
            self->timer = 0;
            nsMenuUtil::clMenuNode *fade = new nsMenuUtil::clFilterNode;
            RankingStartFade(fade);
            RankingInsertFade(&self->list, end.node, fade);
        }
        if (self->phase == 1) {
            if ((float)self->timer > lbl_806D9FB4) {
                FlowCoinDisplay_Show(-1);
                SetTimerModeEnabled(1);
                SyncSlot_ApplyCourseChoice();
                g_lakituStartAnimDone = 0;
                lbl_806D1290 = 0;
                g_rendererGateFlag = 1;
                g_playerData.variant = g_characterId;
                self->state = 0x2A;
            }
        }
        return self->state;
    } else {
        SetSyncTarget(0x28);
        ++self->timer;
        if (IsSyncReached() && self->phase == 0) {
            self->phase = 1;
            self->timer = 0;
            nsMenuUtil::clMenuNode *fade = new nsMenuUtil::clFilterNode;
            RankingStartFade(fade);
            RankingInsertFade(&self->list, end.node, fade);
        }
        if (self->phase == 1) {
            if ((float)self->timer > lbl_806D9FB4) {
                FlowCoinDisplay_Show(-1);
                SetTimerModeEnabled(1);
                SyncSlot_ApplyCourseChoice();
                g_lakituStartAnimDone = 0;
                lbl_806D1290 = 0;
                g_rendererGateFlag = 1;
                g_playerData.variant = g_characterId;
                self->state = 0x2A;
            }
        }
        return self->state;
    }
}

void clFlowBtPlease::Draw() {
    nsMenuUtil::clMenuNode *e;
    RankingFlowNode *node;
    RankingFlowNode *end;
    end = (RankingFlowNode *)&list.last;
    for (node = list.first; node != end; node = node->next) {
        e = node->entry;
        if (e->active) {
            if (e->sprite != 0) SpriteAnim_Draw(e->sprite);
            e->Draw();
            if (e->mode == 1) SpriteHandle_DrawAllLayersThunk2();
        }
    }
}


