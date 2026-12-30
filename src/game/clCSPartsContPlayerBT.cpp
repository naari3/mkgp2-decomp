/* clCSPartsContPlayerBT: a row of four player icons, one per linked cabinet
 * slot. Update reads each slot's state from the PCB sync table and switches the
 * icon's sprite keys.
 *
 * One unit with its class data: base list and vtable in .data, the RTTI names
 * in .rodata after g_contPlayerIconKeyByState, the typeinfos in .sdata. The
 * base clCSPartsInerface's own table is clCSPartsPedal.cpp's. -inline deferred:
 * the functions are written in reverse address order. */
#include "game/SpriteAnimIds.h"
#include "game/CSParts.h"
#include "game/clGame.h"

#include "game/types/SpriteAnimHandle.h"
#include "game/PCBCheck.h"
#include "game/types/PcbSyncTable.h"
#include "game/GameIds.h"
#include "game/types/clCSPartsContPlayerBT.h"
#include "game/SpriteHandle.h"
#include "game/SafeDelete.h"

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

/* What a slot's player is doing, named after the scenes that set it: not in
 * this linked game, still on the result or entry screens, going on to the
 * next race, choosing a figure. */
enum ContSlotState { SLOT_ABSENT, SLOT_WAITING, SLOT_NEXT_RACE, SLOT_FIGURE };

/* The state label (sprite key RES_VS_STATE_PREPARING) per icon state. */
extern "C" const int g_contPlayerIconKeyByState[4] = {
    RES_VS_STATE_OUT, RES_VS_STATE_PREPARING, RES_VS_STATE_READY, RES_VS_STATE_PREPARING
};

struct SlotIcon {
    SpriteAnimHandle *anim;
    int state;
    int slot;
    unsigned char isMe;
    unsigned char locked;
    SlotIcon(int slot_) : anim(0), state(1), slot(slot_), isMe(0), locked(0) {
        if (slot_ == GetMyCabinetIndex()) {
            isMe = 1;
        }
        anim = new SpriteAnimHandle(SPR_ANI_VSID_PLATE_STANDBY);
        anim->SetAnimParamCached(RES_SLOT_LABEL_0, slot_ + RES_SLOT_LABEL_0);
        anim->sprite->SetLoop(1);
        if (isMe == 1) {
            anim->SetAnimParamCached(RES_SLOT_FRAME_0, slot_ + RES_SLOT_FRAME_SELF_0);
        } else {
            anim->SetAnimParamCached(RES_SLOT_FRAME_0, slot_ + RES_SLOT_FRAME_0);
        }
    }
    ~SlotIcon() {
        SAFE_DELETE(anim);
    }
    void SetState(int t);
};

/* What cabinet i of this group is doing, from the flow step it reports:
 * still on the result or entry screens (preparing), on the next-race
 * screen (ready), or on the figure screen. */
static int QuerySlotState(int i) {
    int role = g_localPcbRole;
    int t = SLOT_ABSENT;
    int syncRole = PcbSyncTable_Ptr()->roles[i];
    if (syncRole == role) {
        if (PcbSlot_GetSceneByIndex(i) == SYNC_RACE_EXIT || PcbSlot_GetSceneByIndex(i) == 0x2E ||
            PcbSlot_GetSceneByIndex(i) == SYNC_COIN_MILAGE) {
            t = SLOT_WAITING;
        }
        if (PcbSlot_GetSceneByIndex(i) == FLOW_ENTRY_BT) {
            t = SLOT_WAITING;
        }
        if (PcbSlot_GetSceneByIndex(i) == SYNC_NEXT_RACE) {
            t = SLOT_NEXT_RACE;
        }
    }
    if (PcbSlot_GetSceneByIndex(i) == FLOW_FIGURE_BT) {
        t = SLOT_FIGURE;
    }
    return t;
}

/* A cabinet that goes from the figure screen back to waiting is shown as
 * ready and stays so (locked) until it leaves the group. */
inline void SlotIcon::SetState(int t) {
    if (state == t) {
        return;
    }
    if (t == SLOT_ABSENT) {
        locked = 0;
    }
    if (locked == 1) {
        return;
    }
    if (state == SLOT_FIGURE && t == SLOT_WAITING) {
        state = SLOT_NEXT_RACE;
        locked = 1;
    } else {
        state = t;
    }
    if (state == SLOT_ABSENT) {
        anim->SetKey(RES_SLOT_LABEL_0, RES_SLOT_LABEL_ABSENT);
        if (isMe == 0) {
            anim->SetKey(RES_SLOT_FRAME_0, slot + RES_SLOT_FRAME_ABSENT_0);
        }
    } else {
        anim->SetKey(RES_SLOT_LABEL_0, slot + RES_SLOT_LABEL_0);
        if (isMe == 0) {
            anim->SetKey(RES_SLOT_FRAME_0, slot + RES_SLOT_FRAME_0);
        } else {
            anim->SetKey(RES_SLOT_FRAME_0, slot + RES_SLOT_FRAME_SELF_0);
        }
    }
    if (state != SLOT_WAITING && state != SLOT_FIGURE) {
        anim->SetKey(RES_VS_SPINNER, RES_BLANK);
    } else {
        anim->SetKey(RES_VS_SPINNER, RES_VS_SPINNER);
    }
    anim->SetKey(RES_VS_STATE_PREPARING, g_contPlayerIconKeyByState[state]);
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
        slotState[i] = 0;
    }
    PreloadResource(RES_VS_STATE_OUT);
    PreloadResource(RES_VS_STATE_READY);
    PreloadResource(RES_VS_STATE_PREPARING);
    PreloadResource(RES_VS_SPINNER);
    PreloadResource(RES_SLOT_LABEL_ABSENT);
    PreloadResource(RES_SLOT_LABEL_0);
    PreloadResource(RES_SLOT_FRAME_0);
    PreloadResource(RES_SLOT_FRAME_ABSENT_0);
    for (int i = 0; i < 4; i++) {
        icons[i] = new SlotIcon(i);
        icons[i]->anim->sprite->SetPos(143.0f * i + 105.0f, 387.0f);
    }
}

clCSPartsContPlayerBT::~clCSPartsContPlayerBT() {
    for (int i = 0; i < 4; i++) {
        SAFE_DELETE(icons[i]);
    }
    ReleaseResource(RES_VS_STATE_OUT);
    ReleaseResource(RES_VS_STATE_READY);
    ReleaseResource(RES_VS_STATE_PREPARING);
    ReleaseResource(RES_VS_SPINNER);
    ReleaseResource(RES_SLOT_LABEL_ABSENT);
    ReleaseResource(RES_SLOT_LABEL_0);
    ReleaseResource(RES_SLOT_FRAME_0);
    ReleaseResource(RES_SLOT_FRAME_ABSENT_0);
}

/* Keeps each of the four slot icons on its slot's state; once closing,
 * stops after 15 frames. The icons animate in every state. */
void clCSPartsContPlayerBT::Update() {
    switch (state) {
    case STATE_INIT:
        state = STATE_TRACK;
        break;
    case STATE_TRACK: {
        for (int i = 0; i < 4; i++) {
            slotState[i] = QuerySlotState(i);
            icons[i]->SetState(slotState[i]);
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

void clCSPartsContPlayerBT::Draw() {
    for (int i = 0; i < 4; i++) {
        icons[i]->anim->sprite->Draw();
    }
}

void clCSPartsContPlayerBT::SetLayer(int layer) {
    for (int i = 0; i < 4; i++) {
        icons[i]->anim->sprite->layer = layer;
    }
}

void clCSPartsContPlayerBT::BeginClose() {
    if (closing != 1) {
        closing = 1;
        state = STATE_CLOSING;
    }
}

/* The slots shown as "preparing": waiting or on the figure screen. */
int clCSPartsContPlayerBT::CountPreparing() {
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (slotState[i] == SLOT_WAITING || slotState[i] == SLOT_FIGURE) {
            n++;
        }
    }
    return n;
}
