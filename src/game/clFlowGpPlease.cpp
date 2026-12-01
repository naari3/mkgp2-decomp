/*
 * clFlowGpPlease: the "next race" panel of the grand prix flow
 * (0x801CCAAC..0x801CDDC4), with its two row classes
 * nsFlowGpPlease::clItemInfoNode and nsMenuUtil::clFilterNode.
 *
 * `-inline deferred,noauto`, GC/2.6, definitions in reverse address order.
 * Two marked FAKEMATCHes (docs/notes/rtti_classes.md, "clFlowGpPlease"):
 * - tools/text_order.json (tools/reorder_text.py) moves the row classes'
 *   inline functions after the constructor in the target's order; our
 *   compilers emit them right after their first user.
 * - The never-called dynamic_cast probes at the end of the file allocate
 *   the RTTI names in the target's order (clMenuNode before clItemInfoNode).
 */
#include <list>
#include "game/clFlowCourse.h"
#include "game/FlowCardCheckScene.h"
#include "game/singleton.h"

extern "C" {
extern int g_cupId, g_roundIndex, g_characterId, lbl_806CF110;
extern unsigned char lbl_806D1264[3];
extern unsigned char g_lakituStartAnimDone, lbl_806D1290, g_rendererGateFlag;
extern char g_playerData[];
extern const float lbl_806D9E20, lbl_806D9E24, lbl_806D9E28, lbl_806D9E2C;
extern const float lbl_806D9E30, lbl_806D9E34, lbl_806D9E38, lbl_806D9E3C;
extern const float lbl_806D9E40, lbl_806D9E44, lbl_806D9E48, lbl_806D9E4C;
extern const float lbl_806D9E50, lbl_806D9E54, lbl_806D9E58, lbl_806D9E5C;
extern const float lbl_806D9E60, lbl_806D9E64, lbl_806D9E68;
extern const float lbl_806D9E78, lbl_806D9E7C, lbl_806D9E80;
void SetSyncTarget(int);
void SetupBgSprites(int);
int fn_801D8DB4(int, int, int);
void Sprite_SetAnimParam(CourseSprite *, int, int);
void Sprite_AdvanceAnim(CourseSprite *, float);
void Sprite_Destroy(void *, int);
void fn_801A0550(CourseSprite *);
void fn_801A0004(void *);
int fn_801D8D8C(int);
int fn_801D8DA0(int);
void fn_80209C88();
void fn_80209AC4(int, int);
void fn_801D896C(void *, float, float);
void fn_801D898C(void *, int, int);
void fn_801D8AA0(void *, int);
void fn_801D8A98(void *, int);
void fn_801D895C(void *, float);
void fn_801D878C(void *);
void fn_8011FAFC(ResCtrl *, int);
void fn_8011FAB8(void);
int VSMode_SeedRandomItemSequence(int, int, int);
void fn_801B7CD0(int);
void SetTimerModeEnabled(int);
int GetDisplayBufferIndex();
void RaceSlot_InitSlot(int, int, int, int, int);
void RaceSlot_SetItemSlotByte(int, int, unsigned char);
}

struct GpTween {
    unsigned char active;
    float x, y, z, w, v;
    GpTween() { z = lbl_806D9E20; w = lbl_806D9E20; }
    void Set(float a, float b, float c, float d, float e) {
        x = a; y = b; z = c; w = d; v = e; active = 1;
    }
};

static inline unsigned int PackRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

namespace nsMenuUtil {
/* Defined in game/RankPanel_80144430.cpp (key function Update). */
class clMenuNode {
public:
    clMenuNode(CourseSprite *s, int d) : sprite(s), delay(d) {
        active = 0; flag = 0;
        tween[0].active = 0; tween[1].active = 0; tween[2].active = 0;
        tween[3].active = 0; tween[4].active = 0;
    }
    virtual ~clMenuNode() { Sprite_Destroy(sprite, 1); }
    virtual void Update();
    virtual void Draw();
    void Fade() {
        tween[0].x = lbl_806D9E20; tween[0].y = lbl_806D9E24;
        tween[0].z = lbl_806D9E3C; tween[0].w = lbl_806D9E20;
        tween[0].v = lbl_806D9E20; tween[0].active = 1;
    }
    CourseSprite *sprite;
    int delay;
    GpTween tween[5];
    unsigned char active, flag;
    unsigned char pad86[2]; /* spelled out: other ABIs would put a derived member here */
};

/* Defined in game/RankPanel_80144430.cpp. */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(int id, float x, float size) : clMenuNode(0, 20) {
        text = id; layer = 7; flip = 0;
        tween[3].Set(x, x, lbl_806D9E24, lbl_806D9E20, x);
        tween[4].Set(size, size, lbl_806D9E24, lbl_806D9E20, size);
    }
    virtual ~clSpriteNode();
    virtual void Draw();
    short text;
    int layer;
    unsigned char flip;
};

class clFilterNode : public clMenuNode {
public:
    clFilterNode(int d, unsigned char r_, unsigned char g_, unsigned char b_, int layer_)
        : clMenuNode(0, d) {
        r = r_; g = g_; b = b_; layer = layer_;
    }
    virtual ~clFilterNode() {}
    virtual void Draw() {
        ResCtrl ctrl;
        ctrl.mode = 2;
        ctrl.SetSize(lbl_806D9E7C, lbl_806D9E80);
        ctrl.Show(lbl_806D9E30, lbl_806D9E34, lbl_806D9E24);
        unsigned int color = PackRGBA(r, g, b, (unsigned char)(lbl_806D9E78 * tween[0].v));
        ctrl.SetColor(color);
        fn_8011FAFC(&ctrl, layer);
    }
    unsigned char r, g, b, pad8B;
    int layer;
};
}

struct GpSpriteSlot {
    void *sprite;
    ~GpSpriteSlot() throw() { Sprite_Destroy(sprite, 1); }
};
struct GpTextPayload {
    int flags;
    GpSpriteSlot slot;
    char opaque[0x160 - 8];
    GpTextPayload(int);
};
struct GpPayloadHolder {
    GpTextPayload *p;
    GpPayloadHolder(GpTextPayload *q) : p(q) {}
    ~GpPayloadHolder() throw() { delete p; }
};

namespace nsFlowGpPlease {
class clItemInfoNode : public nsMenuUtil::clMenuNode {
public:
    clItemInfoNode(int id, int x) : nsMenuUtil::clMenuNode(0, 20), holder(new GpTextPayload(0)) {
        fn_801D896C(holder.p, (float)x, lbl_806D9E40);
        fn_801D898C(holder.p, id, 1);
    }
    virtual ~clItemInfoNode() {}
    virtual void Draw() {
        fn_801D895C(holder.p, tween[0].v);
        fn_801D878C(holder.p);
    }
    GpPayloadHolder holder;
};
}

typedef std::list<nsMenuUtil::clMenuNode *> GpNodeList;

class clFlowGpPlease : public clFlowProcess {
public:
    clFlowGpPlease();
    virtual ~clFlowGpPlease();
    virtual int Update();
    virtual void Draw();
    int Poll();
    GpNodeList list;
    int timer;
    unsigned char active;
    int next;
};

#pragma use_lmw_stmw on
clFlowGpPlease::clFlowGpPlease() {
    SetSyncTarget(37);
    active = 0; timer = 0; next = -1;
    SetupBgSprites(0);
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    input->enabled = 1; input->held = 0; input->edge = 0;
    CourseSprite *sprite = new CourseSprite(0x14f, 0, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E34;
    Sprite_SetAnimParam(sprite, 0xa9c, fn_801D8DB4(g_cupId, g_roundIndex, 0));
    Sprite_SetAnimParam(sprite, 0xa9d, fn_801D8DB4(g_cupId, g_roundIndex, 1));
    fn_801A0550(sprite);
    sprite->layer = 0;
    nsMenuUtil::clMenuNode *panel = new nsMenuUtil::clMenuNode(sprite, 0);
    list.push_back(panel);
    sprite = new CourseSprite(0x193, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E38;
    panel = new nsMenuUtil::clMenuNode(sprite, 10);
    panel->Fade();
    list.push_back(panel);
    for (int i = 0; i < 3; i++) {
        panel = new nsFlowGpPlease::clItemInfoNode(lbl_806D1264[i], 118 + i * 202);
        panel->Fade();
        fn_801D8AA0(((nsFlowGpPlease::clItemInfoNode *)panel)->holder.p, 5);
        fn_801D8A98(((nsFlowGpPlease::clItemInfoNode *)panel)->holder.p, 6);
        list.push_back(panel);
    }
    sprite = new CourseSprite(0x195, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E44;
    Sprite_SetAnimParam(sprite, 0x1732, fn_801D8D8C(g_roundIndex));
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    sprite = new CourseSprite(0x194, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E48;
    sprite->scaleX = lbl_806D9E4C; sprite->scaleY = lbl_806D9E24;
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(0x17ae, lbl_806D9E30, lbl_806D9E50);
    panel->tween[1].Set(lbl_806D9E20, lbl_806D9E4C, lbl_806D9E54, lbl_806D9E20, lbl_806D9E20);
    panel->Fade();
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(fn_801D8DA0(g_cupId), lbl_806D9E30, lbl_806D9E58);
    panel->Fade();
    list.push_back(panel);
    if (g_roundIndex >= 4) {
        panel->tween[3].Set(lbl_806D9E5C, lbl_806D9E5C, lbl_806D9E60, lbl_806D9E20, lbl_806D9E5C);
        panel = new nsMenuUtil::clSpriteNode(0x15f4, lbl_806D9E64, lbl_806D9E58);
        panel->Fade();
        list.push_back(panel);
    }
    panel = new nsMenuUtil::clFilterNode(15, 60, 40, 10, 1);
    panel->tween[0].Set(lbl_806D9E20, lbl_806D9E68, lbl_806D9E3C, lbl_806D9E20, lbl_806D9E20);
    list.push_back(panel);
    fn_80209C88();
    fn_80209AC4(g_cupId, g_roundIndex);
}
#pragma use_lmw_stmw reset

clFlowGpPlease::~clFlowGpPlease() {
    for (GpNodeList::iterator it = list.begin(); it != list.end(); ++it) {
        delete *it;
    }
    InputState *input = GetInput();
    input->enabled = 0;
    input->held = 0;
    input->edge = 0;
}

static inline void TickNodes(GpNodeList::iterator it, GpNodeList::iterator end) {
    for (; it != end; ++it) {
        nsMenuUtil::clMenuNode *entry = *it;
        if (entry->delay > 0) { --entry->delay; }
        else {
            if (entry->delay <= 0) entry->active = 1;
            for (int i = 0; i < 5; ++i) {
                if (entry->tween[i].active == 1) {
                    entry->tween[i].v = entry->tween[i].x * (lbl_806D9E24 - entry->tween[i].w) + entry->tween[i].y * entry->tween[i].w;
                    entry->tween[i].w += entry->tween[i].z;
                    if (entry->tween[i].w > lbl_806D9E24) entry->tween[i].w = lbl_806D9E24;
                }
            }
            entry->Update();
            if (entry->sprite) {
                if (entry->tween[0].active == 1) entry->sprite->alpha = entry->tween[0].v;
                if (entry->tween[1].active == 1) entry->sprite->scaleX = entry->tween[1].v;
                if (entry->tween[2].active == 1) entry->sprite->scaleY = entry->tween[2].v;
                if (entry->tween[3].active == 1) entry->sprite->x = entry->tween[3].v;
                if (entry->tween[4].active == 1) entry->sprite->y = entry->tween[4].v;
                Sprite_AdvanceAnim(entry->sprite, lbl_806D9E2C);
            }
        }
    }
}
int clFlowGpPlease::Update() {
    GpNodeList::iterator it = list.begin();
    TickNodes(it, list.end());
    return Poll();
}

static inline void DrawNodes(GpNodeList::iterator it, GpNodeList::iterator end) {
    for (; it != end; ++it) {
        nsMenuUtil::clMenuNode *e = *it;
        if (e->active) {
            if (e->sprite != 0) {
                fn_801A0004(e->sprite);
            }
            e->Draw();
            if (e->flag == 1) {
                fn_8011FAB8();
            }
        }
    }
}
void clFlowGpPlease::Draw() {
    DrawNodes(list.begin(), list.end());
}

int clFlowGpPlease::Poll() {
    int character;
    int slot;
    if (next != -1) return next;
    InputState *input = GetInput();
    unsigned char pressed = input->held == 1;
    ++timer;
    if ((timer >= 300 || (pressed == 1 && timer >= 180)) && active == 0) {
        active = 1; timer = 0;
        nsMenuUtil::clMenuNode *p = new nsMenuUtil::clFilterNode(0, 0, 0, 0, 7);
        p->tween[0].Set(lbl_806D9E20, lbl_806D9E24, lbl_806D9E28, lbl_806D9E20, lbl_806D9E20);
        list.push_back(p);
    }
    if (active == 1 && timer > 31) {
        slot = VSMode_SeedRandomItemSequence(0, g_characterId, 5);
        fn_801B7CD0(-1); SetTimerModeEnabled(1);
        g_lakituStartAnimDone = 0; lbl_806D1290 = 0;
        character = g_characterId;
        RaceSlot_InitSlot(slot, GetDisplayBufferIndex(), character, 1, 0);
        lbl_806CF110 = 1;
        RaceSlot_SetItemSlotByte(slot, 0, lbl_806D1264[0]);
        RaceSlot_SetItemSlotByte(slot, 1, lbl_806D1264[1]);
        RaceSlot_SetItemSlotByte(slot, 2, lbl_806D1264[2]);
        g_rendererGateFlag = 1;
        g_playerData[0x1B8] = g_characterId;
        next = 42;
        InputState *input = GetInput(); input->enabled = 0; input->held = 0; input->edge = 0;
    }
    return next;
}

/* FAKEMATCH: never called, see the top of the file. Parsing the casts
 * allocates the RTTI names in the target's order. */
static inline void *clFlowGpPlease_Probe(clFlowGpPlease *p) { return dynamic_cast<void *>(p); }
static inline void *clFlowProcess_Probe(clFlowProcess *p) { return dynamic_cast<void *>(p); }
static inline void *clMenuNode_Probe(nsMenuUtil::clMenuNode *p) { return dynamic_cast<void *>(p); }
