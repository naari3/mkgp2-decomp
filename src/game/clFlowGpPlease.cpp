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
#include "game/GameIds.h"
#include "game/types/PlayerData.h"
#include "game/clFlowCourse.h"
#include "game/FlowCardCheckScene.h"
#include "game/singleton.h"

extern "C" {
#include "game/clGame.h"
/* the views this file's calls show: CourseUiTables.h returns short from
 * Course_GetPreviewAnimId and sprite/Sprite.h takes short keys (int here, as
 * the header notes), so neither header is included here; Sprite_Destroy and
 * Round_GetLabelAnimId have no header. */
int Course_GetPreviewAnimId(int, int, int);
void Sprite_SetAnimParam(Sprite *, int, int);
void Sprite_Destroy(void *, int);
int Round_GetLabelAnimId(int);
short Cup_GetPanelSpriteId(int);
#include "game/CardReward.h"


}

#include "game/FlowGpPleaseNodes.h"
#include "game/FlowGpPleasePayload.h"
#include "game/FlowGpPleaseItemInfo.h"
#include "game/SpriteHandle.h"
#include "game/clFlow.h"
#include "game/MenuInput.h"
#include "game/MenuInputEnable.h"

inline void nsFlowGpPlease::clItemInfoNode::Draw() {
    holder->SetAlpha(tracks[0].value);
    holder->Draw();
}

typedef std::list<nsMenuUtil::clMenuNode *> GpNodeList;

/* clFlow.cpp, which creates this scene, sees it only through a size-only
 * stand-in (its <list> member would pull the MSL C++ headers in there) */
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

clFlowGpPlease::clFlowGpPlease() {
    SetSyncTarget(FLOW_GP_PLEASE);
    active = 0; timer = 0; next = -1;
    SetupBgSprites(0);
    MenuInput_SetEnabled(1);
    Sprite *sprite = new Sprite(0x14f, 0, 0);
    sprite->x = 320.0f; sprite->y = 240.0f;
    /* fakematch (call): Sprite::SetAnimParam by its C name here and below.
     * natural: sprite->SetAnimParam(0xa9c, ...) (12-27, lane 2: as member
     * calls the unit matches 4 of 12 functions). */
    Sprite_SetAnimParam(sprite, 0xa9c, Course_GetPreviewAnimId(g_cupId, g_roundIndex, 0));
    Sprite_SetAnimParam(sprite, 0xa9d, Course_GetPreviewAnimId(g_cupId, g_roundIndex, 1));
    sprite->Preload();
    sprite->layer = 0;
    nsMenuUtil::clMenuNode *panel = new nsMenuUtil::clMenuNode(sprite, 0);
    list.push_back(panel);
    sprite = new Sprite(0x193, 1, 0);
    sprite->x = 320.0f; sprite->y = 384.0f;
    panel = new nsMenuUtil::clMenuNode(sprite, 10);
    FadeNodeIn(panel);
    list.push_back(panel);
    for (int i = 0; i < 3; i++) {
        panel = new nsFlowGpPlease::clItemInfoNode(g_roundItemChoices[i], 118 + i * 202);
        FadeNodeIn(panel);
        (((nsFlowGpPlease::clItemInfoNode *)panel)->holder.get())->SetLayerAndSprite(5);
        (((nsFlowGpPlease::clItemInfoNode *)panel)->holder.get())->SetLayer(6);
        list.push_back(panel);
    }
    sprite = new Sprite(0x195, 1, 0);
    sprite->x = 320.0f; sprite->y = 150.0f;
    Sprite_SetAnimParam(sprite, 0x1732, Round_GetLabelAnimId(g_roundIndex));
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    sprite = new Sprite(0x194, 1, 0);
    sprite->x = 320.0f; sprite->y = 280.0f;
    sprite->scaleX = 1.05f; sprite->scaleY = 1.0f;
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(320.0f, 114.0f, 0x17ae, 7, 20);
    panel->tracks[1].SetAll(0.0f, 1.05f, 0.05f, 0.0f, 0.0f);
    FadeNodeIn(panel);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(320.0f, 90.0f, Cup_GetPanelSpriteId(g_cupId), 7, 20);
    FadeNodeIn(panel);
    list.push_back(panel);
    if (g_roundIndex >= 4) {
        panel->tracks[3].SetAll(350.0f, 350.0f, 1.0e39f, 0.0f, 350.0f);
        panel = new nsMenuUtil::clSpriteNode(220.0f, 90.0f, 0x15f4, 7, 20);
        FadeNodeIn(panel);
        list.push_back(panel);
    }
    panel = new nsMenuUtil::clFilterNode(15, 60, 40, 10, 1);
    panel->tracks[0].SetAll(0.0f, 0.3f, 0.1f, 0.0f, 0.0f);
    list.push_back(panel);
    CardReward_RollRandomItem();
    CardReward_Pick(g_cupId, g_roundIndex);
}

clFlowGpPlease::~clFlowGpPlease() {
    for (GpNodeList::iterator it = list.begin(); it != list.end(); ++it) {
        delete *it;
    }
    MenuInput_SetEnabled(0);
}

static inline void TickNodes(GpNodeList::iterator it, GpNodeList::iterator end) {
    for (; it != end; ++it) {
        nsMenuUtil::clMenuNode *entry = *it;
        if (entry->delay > 0) { --entry->delay; }
        else {
            if (entry->delay <= 0) entry->active = 1;
            for (int i = 0; i < 5; ++i) {
                if (entry->tracks[i].active == 1) {
                    entry->tracks[i].value = entry->tracks[i].from * (1.0f - entry->tracks[i].t) + entry->tracks[i].to * entry->tracks[i].t;
                    entry->tracks[i].t += entry->tracks[i].speed;
                    if (entry->tracks[i].t > 1.0f) entry->tracks[i].t = 1.0f;
                }
            }
            entry->Update();
            if (entry->sprite) {
                if (entry->tracks[0].active == 1) entry->sprite->alpha = entry->tracks[0].value;
                if (entry->tracks[1].active == 1) entry->sprite->scaleX = entry->tracks[1].value;
                if (entry->tracks[2].active == 1) entry->sprite->scaleY = entry->tracks[2].value;
                if (entry->tracks[3].active == 1) entry->sprite->x = entry->tracks[3].value;
                if (entry->tracks[4].active == 1) entry->sprite->y = entry->tracks[4].value;
                entry->sprite->AdvanceAnim(0.0165f);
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
                e->sprite->Draw();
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
    InputState *input = MenuInput_Get();
    unsigned char pressed = input->held == 1;
    ++timer;
    if ((timer >= 300 || (pressed == 1 && timer >= 180)) && active == 0) {
        active = 1; timer = 0;
        nsMenuUtil::clMenuNode *p = new nsMenuUtil::clFilterNode(0, 0, 0, 0, 7);
        p->tracks[0].SetAll(0.0f, 1.0f, 0.033333335f, 0.0f, 0.0f);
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
        next = FLOW_FINISHED;
        MenuInput_SetEnabled(0);
    }
    return next;
}

/* FAKEMATCH: never called, see the top of the file. Parsing the casts
 * allocates the RTTI names in the target's order. */
static inline void *clFlowGpPlease_Probe(clFlowGpPlease *p) { return dynamic_cast<void *>(p); }
static inline void *clFlowProcess_Probe(clFlowProcess *p) { return dynamic_cast<void *>(p); }
static inline void *clMenuNode_Probe(nsMenuUtil::clMenuNode *p) { return dynamic_cast<void *>(p); }
