/*
 * clFlowGpPlease: the "next race" panel of the grand prix flow
 * (0x801CCAAC..0x801CDDC4), with its two row classes
 * nsFlowGpPlease::clItemInfoNode and nsMenuUtil::clFilterNode.
 *
 * `-inline deferred,noauto -sym on`, GC/2.6, definitions in reverse address
 * order. The row classes live in three headers so that their inline
 * functions get per-header .text sections in the target's order.
 * One marked FAKEMATCH (docs/notes/rtti_classes.md, "clFlowGpPlease"):
 * - The never-called dynamic_cast probes at the end of the file allocate
 *   the RTTI names in the target's order (clMenuNode before clItemInfoNode).
 */
#include <list>
#include "game/types/PlayerData.h"
#include "game/clFlowCourse.h"
#include "game/FlowCardCheckScene.h"
#include "game/singleton.h"

extern "C" {
extern int g_cupId, g_roundIndex, g_characterId, g_itemChoiceMode;
extern unsigned char g_roundItemChoices[3];
extern unsigned char g_lakituStartAnimDone, g_autoAccelerate, g_rendererGateFlag;
extern PlayerData g_playerData;
extern const float lbl_806D9E20, lbl_806D9E24, lbl_806D9E28, lbl_806D9E2C;
extern const float lbl_806D9E30, lbl_806D9E34, lbl_806D9E38, lbl_806D9E3C;
extern const float lbl_806D9E40, lbl_806D9E44, lbl_806D9E48, lbl_806D9E4C;
extern const float lbl_806D9E50, lbl_806D9E54, lbl_806D9E58, lbl_806D9E5C;
extern const float lbl_806D9E60, lbl_806D9E64, lbl_806D9E68;
extern const float lbl_806D9E78, lbl_806D9E7C, lbl_806D9E80;
void SetSyncTarget(int);
void SetupBgSprites(int);
int Course_GetPreviewAnimId(int, int, int);
void Sprite_SetAnimParam(Sprite *, int, int);
void Sprite_AdvanceAnim(Sprite *, float);
void Sprite_Destroy(void *, int);
void SpriteAnim_Preload(Sprite *);
void SpriteAnim_Draw(void *);
int Round_GetLabelAnimId(int);
short Cup_GetPanelSpriteId(int);
void CardReward_RollRandomItem();
void CardReward_Pick(int, int);
void KartInfoPanel_SetPos(void *, float, float);
void ItemInfoPanel_SetItem(void *, int, int);
void KartInfoPanel_SetLayerAndSprite(void *, int);
void KartInfoPanel_SetLayer(void *, int);
void KartInfoPanel_SetAlpha(void *, float);
void KartInfoPanel_Draw(void *);
void SpriteHandle_DrawOnce(ResCtrl *, int);
void SpriteHandle_DrawAllLayersThunk2(void);
int VSMode_SeedRandomItemSequence(int, int, int);
void FlowCoinDisplay_Show(int);
void SetTimerModeEnabled(int);
int GetDisplayBufferIndex();
void RaceSlot_InitSlot(int, int, int, int, int);
void RaceSlot_SetItemSlotByte(int, int, unsigned char);
}

#include "game/FlowGpPleaseNodes.h"
#include "game/FlowGpPleasePayload.h"
#include "game/FlowGpPleaseItemInfo.h"

inline void nsFlowGpPlease::clItemInfoNode::Draw() {
    KartInfoPanel_SetAlpha(holder.p, tracks[0].value);
    KartInfoPanel_Draw(holder.p);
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
    Sprite *sprite = new Sprite(0x14f, 0, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E34;
    Sprite_SetAnimParam(sprite, 0xa9c, Course_GetPreviewAnimId(g_cupId, g_roundIndex, 0));
    Sprite_SetAnimParam(sprite, 0xa9d, Course_GetPreviewAnimId(g_cupId, g_roundIndex, 1));
    SpriteAnim_Preload(sprite);
    sprite->layer = 0;
    nsMenuUtil::clMenuNode *panel = new nsMenuUtil::clMenuNode(sprite, 0);
    list.push_back(panel);
    sprite = new Sprite(0x193, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E38;
    panel = new nsMenuUtil::clMenuNode(sprite, 10);
    FadeNodeIn(panel);
    list.push_back(panel);
    for (int i = 0; i < 3; i++) {
        panel = new nsFlowGpPlease::clItemInfoNode(g_roundItemChoices[i], 118 + i * 202);
        FadeNodeIn(panel);
        KartInfoPanel_SetLayerAndSprite(((nsFlowGpPlease::clItemInfoNode *)panel)->holder.p, 5);
        KartInfoPanel_SetLayer(((nsFlowGpPlease::clItemInfoNode *)panel)->holder.p, 6);
        list.push_back(panel);
    }
    sprite = new Sprite(0x195, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E44;
    Sprite_SetAnimParam(sprite, 0x1732, Round_GetLabelAnimId(g_roundIndex));
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    sprite = new Sprite(0x194, 1, 0);
    sprite->x = lbl_806D9E30; sprite->y = lbl_806D9E48;
    sprite->scaleX = lbl_806D9E4C; sprite->scaleY = lbl_806D9E24;
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(lbl_806D9E30, lbl_806D9E50, 0x17ae, 7, 20);
    panel->tracks[1].SetAll(lbl_806D9E20, lbl_806D9E4C, lbl_806D9E54, lbl_806D9E20, lbl_806D9E20);
    FadeNodeIn(panel);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(lbl_806D9E30, lbl_806D9E58, Cup_GetPanelSpriteId(g_cupId), 7, 20);
    FadeNodeIn(panel);
    list.push_back(panel);
    if (g_roundIndex >= 4) {
        panel->tracks[3].SetAll(lbl_806D9E5C, lbl_806D9E5C, lbl_806D9E60, lbl_806D9E20, lbl_806D9E5C);
        panel = new nsMenuUtil::clSpriteNode(lbl_806D9E64, lbl_806D9E58, 0x15f4, 7, 20);
        FadeNodeIn(panel);
        list.push_back(panel);
    }
    panel = new nsMenuUtil::clFilterNode(15, 60, 40, 10, 1);
    panel->tracks[0].SetAll(lbl_806D9E20, lbl_806D9E68, lbl_806D9E3C, lbl_806D9E20, lbl_806D9E20);
    list.push_back(panel);
    CardReward_RollRandomItem();
    CardReward_Pick(g_cupId, g_roundIndex);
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
                if (entry->tracks[i].active == 1) {
                    entry->tracks[i].value = entry->tracks[i].from * (lbl_806D9E24 - entry->tracks[i].t) + entry->tracks[i].to * entry->tracks[i].t;
                    entry->tracks[i].t += entry->tracks[i].speed;
                    if (entry->tracks[i].t > lbl_806D9E24) entry->tracks[i].t = lbl_806D9E24;
                }
            }
            entry->Update();
            if (entry->sprite) {
                if (entry->tracks[0].active == 1) entry->sprite->alpha = entry->tracks[0].value;
                if (entry->tracks[1].active == 1) entry->sprite->scaleX = entry->tracks[1].value;
                if (entry->tracks[2].active == 1) entry->sprite->scaleY = entry->tracks[2].value;
                if (entry->tracks[3].active == 1) entry->sprite->x = entry->tracks[3].value;
                if (entry->tracks[4].active == 1) entry->sprite->y = entry->tracks[4].value;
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
                SpriteAnim_Draw(e->sprite);
            }
            e->Draw();
            if (e->flush == 1) {
                SpriteHandle_DrawAllLayersThunk2();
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
        p->tracks[0].SetAll(lbl_806D9E20, lbl_806D9E24, lbl_806D9E28, lbl_806D9E20, lbl_806D9E20);
        list.push_back(p);
    }
    if (active == 1 && timer > 31) {
        slot = VSMode_SeedRandomItemSequence(0, g_characterId, 5);
        FlowCoinDisplay_Show(-1); SetTimerModeEnabled(1);
        g_lakituStartAnimDone = 0; g_autoAccelerate = 0;
        character = g_characterId;
        RaceSlot_InitSlot(slot, GetDisplayBufferIndex(), character, 1, 0);
        g_itemChoiceMode = 1;
        RaceSlot_SetItemSlotByte(slot, 0, g_roundItemChoices[0]);
        RaceSlot_SetItemSlotByte(slot, 1, g_roundItemChoices[1]);
        RaceSlot_SetItemSlotByte(slot, 2, g_roundItemChoices[2]);
        g_rendererGateFlag = 1;
        g_playerData.variant = g_characterId;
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
