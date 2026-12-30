/*
 * clFlowGpPlease: the "next race" panel of the grand prix flow
 * (0x801CCAAC..0x801CDDC4), with its two row classes
 * nsFlowGpPlease::clItemInfoNode and nsMenuUtil::clFilterNode.
 *
 * `-inline deferred,noauto -sym on`, GC/2.6, definitions in reverse address
 * order. The row classes live in three headers so that their inline
 * functions get per-header .text sections in the target's order.
 * clSpriteNode's weak table and functions, which the linker drops, fix the
 * order of the class names and of the float pool (docs/notes/rtti_classes.md,
 * "clFlowGpPlease").
 */
#include <list>
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/PlayerData.h"
#include "game/clFlowCourse.h"
#include "game/clGame.h"
#include "game/CourseUiTables.h"
#include "game/CardReward.h"
#include "game/FlowGpPleaseNodes.h"
#include "game/types/ItemInfoPanel.h"
#include "game/FlowGpPleaseItemInfo.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clFlowGpPlease.h"

inline void nsFlowGpPlease::clItemInfoNode::Draw() {
    holder->SetAlpha(tracks[0].value);
    holder->Draw();
}

/* The GP round info screen: the course background, the item choices of the
 * round and the round number, as fading menu nodes. */
clFlowGpPlease::clFlowGpPlease() {
    SetSyncTarget(FLOW_GP_PLEASE);
    active = 0;
    timer = 0;
    next = -1;
    SetupBgSprites(0);
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    Sprite *sprite = new Sprite(SPR_TAB_BGIMG, 0);
    sprite->SetPos(320.0f, 240.0f);
    sprite->SetAnimParam(RES_BG_MR_5A, Course_GetBgImage(g_cupId, g_roundIndex, 0));
    sprite->SetAnimParam(RES_BG_MR_5B, Course_GetBgImage(g_cupId, g_roundIndex, 1));
    sprite->Preload();
    sprite->layer = 0;
    nsMenuUtil::clMenuNode *panel = new nsMenuUtil::clMenuNode(sprite, 0);
    list.push_back(panel);
    sprite = new Sprite(SPR_TAB_GPINFO_BG);
    sprite->SetPos(320.0f, 384.0f);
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
    sprite = new Sprite(SPR_TAB_GPINFO_ROUND);
    sprite->SetPos(320.0f, 150.0f);
    sprite->SetAnimParam(RES_ROUND_DIGIT_1, Round_GetLabelAnimId(g_roundIndex));
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    sprite = new Sprite(SPR_TAB_GPINFO_MSGLINE);
    sprite->SetPos(320.0f, 280.0f);
    sprite->SetScale(1.05f, 1.0f);
    panel = new nsMenuUtil::clMenuNode(sprite, 20);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(320.0f, 114.0f, RES_ITEMINFO_RED_LINE, 7, 20);
    panel->tracks[1].SetAll(0.0f, 1.05f, 0.05f, 0.0f, 0.0f);
    FadeNodeIn(panel);
    list.push_back(panel);
    panel = new nsMenuUtil::clSpriteNode(320.0f, 90.0f, Cup_GetNameSprite(g_cupId), 7, 20);
    FadeNodeIn(panel);
    list.push_back(panel);
    if (g_roundIndex >= ROUND_INDEX_URA_FIRST) {
        /* moves the cup name right to make room for the star; the step
         * 1.0e39f is past FLT_MAX (infinity), so it is there at once */
        panel->tracks[3].SetAll(350.0f, 350.0f, 1.0e39f, 0.0f, 350.0f);
        panel = new nsMenuUtil::clSpriteNode(220.0f, 90.0f, RES_CARDINFO_URA_STAR, 7, 20);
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
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
}

int clFlowGpPlease::Update() {
    GpNodeList::iterator it = list.begin();
    for (; it != list.end(); ++it) {
        (*it)->Tick();
    }
    return Poll();
}

void clFlowGpPlease::Draw() {
    GpNodeList::iterator end = list.end();
    for (GpNodeList::iterator it = list.begin(); it != end; ++it) {
        (*it)->Render();
    }
}

/* After 300 frames (180 with a press) fades the panel out over 30 frames,
 * then sets up the race: CPUs in the other slots, the player's slot with
 * the round's three chosen items, the timer on, and the character kept as
 * the card's last one. Returns FLOW_FINISHED from then on, else -1. */
int clFlowGpPlease::Poll() {
    int character;
    if (next != -1) {
        return next;
    }
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    unsigned char pressed = input->command == MENUCMD_DECIDE;
    ++timer;
    if ((timer >= 300 || (pressed == 1 && timer >= 180)) && active == 0) {
        active = 1;
        timer = 0;
        nsMenuUtil::clMenuNode *p = new nsMenuUtil::clFilterNode(0, 0, 0, 0, 7);
        p->tracks[0].SetAll(0.0f, 1.0f, 1.0f / 30.0f, 0.0f, 0.0f);
        list.push_back(p);
    }
    if (active == 1 && timer > 31) {
        int slot = RaceSlot_FillRandomCpus(0, g_characterId, 5);
        FlowCoinDisplay_Show(-1);
        SetTimerModeEnabled(1);
        g_lakituStartAnimDone = 0;
        g_autoAccelerate = 0;
        character = g_characterId;
        RaceSlot_InitSlot(slot, GetDisplayBufferIndex(), character, 1, 0);
        g_itemChoiceMode = 1;
        RaceSlot_SetItemSlotByte(slot, 0, g_roundItemChoices[0]);
        RaceSlot_SetItemSlotByte(slot, 1, g_roundItemChoices[1]);
        RaceSlot_SetItemSlotByte(slot, 2, g_roundItemChoices[2]);
        g_raceTimerOn = 1;
        g_playerData.lastCharacter = g_characterId;
        next = FLOW_FINISHED;
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    }
    return next;
}
