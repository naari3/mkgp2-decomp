#pragma push
#pragma exceptions off
#include "game/types/ItemEffectCallback.h"

#include "game/types/ItemEffectState.h"

extern ItemEffectCallback lbl_803F1C68;
extern ItemEffectCallback ItemEffectState_Init_data_803FE078[];
extern const float lbl_806D2F58;

/* 0x8007B44C */
void *ItemEffectMgr_GetPickedSlot(ItemEffectState *st)
{
    if ((void *)st->picked == 0) {
        return 0;
    }
    return &st->picked;
}

/* 0x8007B468: init an item effect state and pick its tick callback. */
void ItemEffectState_Init(ItemEffectState *st, int type)
{
    ItemEffectCallback *tbl = ItemEffectState_Init_data_803FE078;

    st->picked = 0;
    st->scale = lbl_806D2F58;
    st->index = -1;
    st->flags = 0;
    st->type = type;
    st->target = -1;
    switch (st->type) {
    case 1:
        st->cb = tbl[0];
        break;
    case 9:
        st->cb = tbl[1];
        break;
    case 6:
        st->cb = tbl[2];
        break;
    default:
        st->cb = lbl_803F1C68;
        break;
    }
}
#pragma pop

#pragma cplusplus on
#include "game/types/pmf.h"
/* ItemEffectMgr_TickPickLowestTimer @ 0x8007B534: polls every kart slot for
 * a pending item effect and picks the one with the lowest timer, keeping
 * the previous pick when it is still pending. */

extern "C" {
extern const float lbl_806D2F58;
int GetKartSlotKartVariant(int slot);
}

struct ItemPickEntry {
    void *source;
    float timer;
    int target;
    int repeat;
};

struct ItemEffectMgr;
PMF_TYPE(ItemEffectMgrPoll, ItemEffectMgr, void, (int variant, ItemPickEntry *entry));
struct ItemEffectMgr {
    int pad_0;
    int picked;
    void *owner;
    ItemEffectMgrPoll poll;
    ItemPickEntry cur;

    void ResetEntry(ItemPickEntry *e)
    {
        if (e == 0) {
            e = &cur;
        }
        e->source = 0;
        e->timer = lbl_806D2F58;
        e->target = -1;
        e->repeat = 0;
    }
};

extern "C" int ItemEffectMgr_TickPickLowestTimer(ItemEffectMgr *self)
{
    ItemPickEntry entries[8];
    int i;
    int best;

    if (self->owner == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        self->ResetEntry(&entries[i]);
        if (PMF_IS_SET(self->poll)) {
            PMF_CALL(self, self->poll)(GetKartSlotKartVariant(i), &entries[i]);
        }
    }
    best = -1;
    for (i = 0; i < 8; i++) {
        if (entries[i].target >= 0) {
            if (i == self->picked) {
                best = i;
                break;
            }
            if (best == -1) {
                best = i;
            } else if (entries[i].timer < entries[best].timer) {
                best = i;
            }
        }
    }
    if (best != -1) {
        if (self->cur.source == entries[best].source) {
            self->cur.repeat++;
        } else {
            self->cur.repeat = 1;
        }
        self->cur.source = entries[best].source;
        self->cur.timer = entries[best].timer;
        self->cur.target = entries[best].target;
    } else {
        self->ResetEntry(0);
    }
    self->picked = best;
    return 1;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma push
#pragma exceptions off

/* 0x8007B74C: reset an item effect state to its defaults. */
void ItemEffectState_DefaultInit(ItemEffectState *st, int owner)
{
    st->owner = owner;
    st->type = -1;
    st->target = -1;
    st->cb = lbl_803F1C68;
    st->picked = 0;
    st->scale = lbl_806D2F58;
    st->index = -1;
    st->flags = 0;
}
#pragma pop

