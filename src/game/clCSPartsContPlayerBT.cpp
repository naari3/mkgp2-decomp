/*
 * clCSPartsContPlayerBT: a row of four player icons, one per linked
 * cabinet slot (was TeamIconRow). Update reads each slot's state from the
 * PCB sync table and switches the icon's sprite keys.
 *
 * One unit with its class data: base list and vtable in .data, the RTTI
 * names in .rodata after g_contPlayerIconKeyByState, the typeinfos in .sdata. The base
 * clCSPartsInerface is keyed in clCSPartsPedal.cpp.
 */
#include "game/sprite/Sprite.h"
#include "game/SpriteAnimParamBlock.h"
#include "game/CSParts.h"
#include "game/clGame.h"

#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"

extern "C" {
/* PCBCheck.c functions; PCBCheck.h declares PcbSlot_GetSceneByIndex unsigned, see below */
unsigned char *PcbSyncTable_Ptr(void);
int PcbSlot_GetSceneByIndex(int slot); /* not PCBCheck.h's unsigned int: the compares below are signed (cmpwi) in the target */

}

/* Value of sprite key 0x157A per icon state. */
extern "C" const int g_contPlayerIconKeyByState[4] = {
    5499, 5498, 5497, 5498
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
        anim->SetAnimParamCached(0x1567, s + 0x1567);
        anim->sprite->SetFlag(1);
        if (isMe == 1) {
            anim->SetAnimParamCached(0x156D, s + 0x1571);
        } else {
            anim->SetAnimParamCached(0x156D, s + 0x156D);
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
        if (PcbSlot_GetSceneByIndex(i) == 0x2D || PcbSlot_GetSceneByIndex(i) == 0x2E ||
            PcbSlot_GetSceneByIndex(i) == 0x2F) {
            t = 1;
        }
        if (PcbSlot_GetSceneByIndex(i) == 0x31) {
            t = 1;
        }
        if (PcbSlot_GetSceneByIndex(i) == 0x32) {
            t = 2;
        }
    }
    if (PcbSlot_GetSceneByIndex(i) == 0x30) {
        t = 3;
    }
    return t;
}

void clCSPartsContPlayerBT::Update() {
    TeamIcon *ic;
    clCSPartsContPlayerBT *cursor;
    switch (state) {
    case STATE_INIT:
        state = STATE_TRACK;
        break;
    case STATE_TRACK: {
        int i = 0;
        for (cursor = this; i < 4; i++, cursor = (clCSPartsContPlayerBT *)((char *)cursor + sizeof(int))) {
            cursor->team[0] = QuerySlotTeam(i);
            ic = cursor->icons[0];
            int t = cursor->team[0];
            if (ic->state == t) {
                continue;
            }
            if (t == 0) {
                ic->locked = 0;
            }
            if (ic->locked == 1) {
                continue;
            }
            if (ic->state == 3 && t == 1) {
                ic->state = 2;
                ic->locked = 1;
            } else {
                ic->state = t;
            }
            if (ic->state == 0) {
                ic->anim->SetKey(0x1567, 0x156B);
                if (ic->isMe == 0) {
                    ic->anim->SetKey(0x156D, ic->slot + 0x1575);
                }
            } else {
                ic->anim->SetKey(0x1567, ic->slot + 0x1567);
                if (ic->isMe == 0) {
                    ic->anim->SetKey(0x156D, ic->slot + 0x156D);
                } else {
                    ic->anim->SetKey(0x156D, ic->slot + 0x1571);
                }
            }
            if (ic->state != 1 && ic->state != 3) {
                ic->anim->SetKey(0x156C, 0x1ECD);
            } else {
                ic->anim->SetKey(0x156C, 0x156C);
            }
            ic->anim->SetKey(0x157A, g_contPlayerIconKeyByState[ic->state]);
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
    ReleaseResource(0x156B);
    ReleaseResource(0x1567);
    ReleaseResource(0x156D);
    ReleaseResource(0x1575);
}

clCSPartsContPlayerBT::clCSPartsContPlayerBT() {
    state = STATE_INIT;
    x1C = 0.0f;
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
    PreloadResource(0x156B);
    PreloadResource(0x1567);
    PreloadResource(0x156D);
    PreloadResource(0x1575);
    for (int i = 0; i < 4; i++) {
        icons[i] = new TeamIcon(i);
        Sprite *o = icons[i]->anim->sprite;
        o->x = 143.0f * i + 105.0f;
        o->y = 387.0f;
    }
}
