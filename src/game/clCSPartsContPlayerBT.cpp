/*
 * clCSPartsContPlayerBT: a row of four player icons, one per linked
 * cabinet slot. Update reads each slot's state from the
 * PCB sync table and switches the icon's sprite keys.
 *
 * One unit with its class data: base list and vtable in .data, the RTTI
 * names in .rodata after g_contPlayerIconKeyByState, the typeinfos in .sdata. The base
 * clCSPartsInerface is keyed in clCSPartsPedal.cpp.
 */
#include "game/sprite/Sprite.h"
#include "game/CSParts.h"
#include "game/clGame.h"

#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"
#include "game/PCBCheck.h"

/* Images of the icon animation, one of each per slot (+ slot 0..3). The
 * animation keys its two parts by slot 0's images. State 0 is a slot that
 * is not in this linked game. */
enum ContPlayerResource {
    RES_SLOT_LABEL_0 = 0x1567,
    RES_SLOT_LABEL_ABSENT = 0x156B,   /* one image for every slot */
    RES_SLOT_FRAME_0 = 0x156D,
    RES_SLOT_FRAME_SELF_0 = 0x1571,   /* this cabinet's own slot */
    RES_SLOT_FRAME_ABSENT_0 = 0x1575
};

/* Value of sprite key 0x157A per icon state. */
extern "C" const int g_contPlayerIconKeyByState[4] = {
    0x157B, 0x157A, 0x1579, 0x157A
};

struct TeamIcon {
    SpriteAnimHandle *anim;
    int state;
    int slot;
    unsigned char isMe;
    unsigned char locked;
    TeamIcon(int s) : anim(0), state(1), slot(s), isMe(0), locked(0) {
        if (s == GetDisplayBufferIndex()) {
            isMe = 1;
        }
        anim = new SpriteAnimHandle(0xC9);
        anim->SetAnimParamCached(RES_SLOT_LABEL_0, s + RES_SLOT_LABEL_0);
        anim->sprite->SetFlag(1);
        if (isMe == 1) {
            anim->SetAnimParamCached(RES_SLOT_FRAME_0, s + RES_SLOT_FRAME_SELF_0);
        } else {
            anim->SetAnimParamCached(RES_SLOT_FRAME_0, s + RES_SLOT_FRAME_0);
        }
    }
    ~TeamIcon() {
        if (anim != 0) {
            delete anim;
            anim = 0;
        }
    }
};

#include "game/types/clCSPartsContPlayerBT.h"
#include "game/SpriteHandle.h"

int clCSPartsContPlayerBT::CountFlagged() {
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (team[i] == 1 || team[i] == 3) {
            n++;
        }
    }
    return n;
}

void clCSPartsContPlayerBT::BeginClose() {
    if (closing != 1) {
        closing = 1;
        state = STATE_CLOSING;
    }
}

void clCSPartsContPlayerBT::SetLayer(int layer) {
    for (int i = 0; i < 4; i++) {
        icons[i]->anim->sprite->layer = layer;
    }
}

void clCSPartsContPlayerBT::Draw() {
    for (int i = 0; i < 4; i++) {
        icons[i]->anim->sprite->Draw();
    }
}

static inline int QuerySlotTeam(int i) {
    int role = g_localPcbRole;
    int t = 0;
    int syncRole = PcbSyncTable_Ptr()[i + 4];
    if (syncRole == role) {
        if (PcbSlot_GetSceneByIndex(i) == SYNC_RACE_EXIT || PcbSlot_GetSceneByIndex(i) == 0x2E ||
            PcbSlot_GetSceneByIndex(i) == SYNC_COIN_MILAGE) {
            t = 1;
        }
        if (PcbSlot_GetSceneByIndex(i) == FLOW_ENTRY_BT) {
            t = 1;
        }
        if (PcbSlot_GetSceneByIndex(i) == SYNC_NEXT_RACE) {
            t = 2;
        }
    }
    if (PcbSlot_GetSceneByIndex(i) == FLOW_FIGURE_BT) {
        t = 3;
    }
    return t;
}

static inline void SetTeam(TeamIcon *ic, int t) {
    if (ic->state == t) {
        return;
    }
    if (t == 0) {
        ic->locked = 0;
    }
    if (ic->locked == 1) {
        return;
    }
    if (ic->state == 3 && t == 1) {
        ic->state = 2;
        ic->locked = 1;
    } else {
        ic->state = t;
    }
    if (ic->state == 0) {
        ic->anim->SetKey(RES_SLOT_LABEL_0, RES_SLOT_LABEL_ABSENT);
        if (ic->isMe == 0) {
            ic->anim->SetKey(RES_SLOT_FRAME_0, ic->slot + RES_SLOT_FRAME_ABSENT_0);
        }
    } else {
        ic->anim->SetKey(RES_SLOT_LABEL_0, ic->slot + RES_SLOT_LABEL_0);
        if (ic->isMe == 0) {
            ic->anim->SetKey(RES_SLOT_FRAME_0, ic->slot + RES_SLOT_FRAME_0);
        } else {
            ic->anim->SetKey(RES_SLOT_FRAME_0, ic->slot + RES_SLOT_FRAME_SELF_0);
        }
    }
    if (ic->state != 1 && ic->state != 3) {
        ic->anim->SetKey(0x156C, RES_BLANK);
    } else {
        ic->anim->SetKey(0x156C, 0x156C);
    }
    ic->anim->SetKey(0x157A, g_contPlayerIconKeyByState[ic->state]);
}

void clCSPartsContPlayerBT::Update() {
    switch (state) {
    case STATE_INIT:
        state = STATE_TRACK;
        break;
    case STATE_TRACK: {
        for (int i = 0; i < 4; i++) {
            team[i] = QuerySlotTeam(i);
            SetTeam(icons[i], team[i]);
        }
        break;
    }
    case STATE_CLOSING:
        timer++;
        if (timer >= 15) {
            state = STATE_CLOSED;
        }
        break;
    }
    frame++;
    for (int i = 0; i < 4; i++) {
        icons[i]->anim->sprite->AdvanceAnim(0.0165f);
    }
}

clCSPartsContPlayerBT::~clCSPartsContPlayerBT() {
    for (int i = 0; i < 4; i++) {
        if (icons[i] != 0) {
            delete icons[i];
            icons[i] = 0;
        }
    }
    ReleaseResource(0x157B);
    ReleaseResource(0x1579);
    ReleaseResource(0x157A);
    ReleaseResource(0x156C);
    ReleaseResource(RES_SLOT_LABEL_ABSENT);
    ReleaseResource(RES_SLOT_LABEL_0);
    ReleaseResource(RES_SLOT_FRAME_0);
    ReleaseResource(RES_SLOT_FRAME_ABSENT_0);
}

clCSPartsContPlayerBT::clCSPartsContPlayerBT() {
    state = STATE_INIT;
    unused1C = 0.0f;
    frame = 0;
    timer = 0;
    closing = 0;
    for (int i = 0; i < 4; i++) {
        icons[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        team[i] = 0;
    }
    PreloadResource(0x157B);
    PreloadResource(0x1579);
    PreloadResource(0x157A);
    PreloadResource(0x156C);
    PreloadResource(RES_SLOT_LABEL_ABSENT);
    PreloadResource(RES_SLOT_LABEL_0);
    PreloadResource(RES_SLOT_FRAME_0);
    PreloadResource(RES_SLOT_FRAME_ABSENT_0);
    for (int i = 0; i < 4; i++) {
        icons[i] = new TeamIcon(i);
        Sprite *o = icons[i]->anim->sprite;
        o->x = 143.0f * i + 105.0f;
        o->y = 387.0f;
    }
}
