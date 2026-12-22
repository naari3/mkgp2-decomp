/*
 * clCSPartsContPlayerBT: a row of four player icons, one per linked
 * cabinet slot (was TeamIconRow). Update reads each slot's state from the
 * PCB sync table and switches the icon's sprite keys.
 *
 * One unit with its class data: base list and vtable in .data, the RTTI
 * names in .rodata after clCSPartsContPlayerBT_Update_rodata_803C53C0, the typeinfos in .sdata. The base
 * clCSPartsInerface is keyed in clCSPartsPedal.cpp.
 */
#include "game/CSParts.h"

#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"

extern "C" {
extern int g_localPcbRole;
unsigned char *PcbSyncTable_Ptr(void);
int PcbSlot_GetSceneByIndex(int slot);
void SpriteAnimParamBlock_SetKey(SpriteAnimHandle *s, int key, int value);
void SpriteAnimParamBlock_SetAnimParamCached(SpriteAnimHandle *s, int key, int value);
void SpriteAnim_SetFlag(Sprite *o, int loop);
void SpriteAnim_Draw(Sprite *o);
void Sprite_AdvanceAnim(Sprite *o, float step);
void ReleaseResource(int res);
int GetDisplayBufferIndex(void);
}

/* Value of sprite key 0x157A per icon state. */
extern "C" const int clCSPartsContPlayerBT_Update_rodata_803C53C0[4] = {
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
        SpriteAnimParamBlock_SetAnimParamCached(anim, 0x1567, s + 0x1567);
        SpriteAnim_SetFlag(anim->sprite, 1);
        if (isMe == 1) {
            SpriteAnimParamBlock_SetAnimParamCached(anim, 0x156D, s + 0x1571);
        } else {
            SpriteAnimParamBlock_SetAnimParamCached(anim, 0x156D, s + 0x156D);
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
        state = 2;
    }
}

void clCSPartsContPlayerBT::SetLayer(int layer) {
    icons[0]->anim->sprite->layer = layer;
    icons[1]->anim->sprite->layer = layer;
    icons[2]->anim->sprite->layer = layer;
    icons[3]->anim->sprite->layer = layer;
}

void clCSPartsContPlayerBT::Draw() {
    for (int i = 0; i < 4; i++) {
        SpriteAnim_Draw(icons[i]->anim->sprite);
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
    case 0:
        state = 1;
        break;
    case 1: {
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
                SpriteAnimParamBlock_SetKey(ic->anim, 0x1567, 0x156B);
                if (ic->isMe == 0) {
                    SpriteAnimParamBlock_SetKey(ic->anim, 0x156D, ic->slot + 0x1575);
                }
            } else {
                SpriteAnimParamBlock_SetKey(ic->anim, 0x1567, ic->slot + 0x1567);
                if (ic->isMe == 0) {
                    SpriteAnimParamBlock_SetKey(ic->anim, 0x156D, ic->slot + 0x156D);
                } else {
                    SpriteAnimParamBlock_SetKey(ic->anim, 0x156D, ic->slot + 0x1571);
                }
            }
            if (ic->state != 1 && ic->state != 3) {
                SpriteAnimParamBlock_SetKey(ic->anim, 0x156C, 0x1ECD);
            } else {
                SpriteAnimParamBlock_SetKey(ic->anim, 0x156C, 0x156C);
            }
            SpriteAnimParamBlock_SetKey(ic->anim, 0x157A, clCSPartsContPlayerBT_Update_rodata_803C53C0[ic->state]);
        }
        break;
    }
    case 2:
        timer++;
        if (timer >= 15) {
            state = 3;
        }
        break;
    }
    frame++;
    for (int i = 0; i < 4; i++) {
        Sprite_AdvanceAnim(icons[i]->anim->sprite, 0.0165f);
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
    state = 0;
    x1C = 0.0f;
    frame = 0;
    timer = 0;
    closing = 0;
    icons[0] = 0;
    icons[1] = 0;
    icons[2] = 0;
    icons[3] = 0;
    team[0] = 0;
    team[1] = 0;
    team[2] = 0;
    team[3] = 0;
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
