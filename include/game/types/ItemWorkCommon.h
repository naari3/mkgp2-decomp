#ifndef GAME_TYPES_ITEMWORKCOMMON_H
#define GAME_TYPES_ITEMWORKCOMMON_H

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

/* The item's slot in the race context, through which karts and the lock-on
 * screen see it (ItemTracker.cpp). */
enum ItemTrackState {
    ITEMTRACK_LOCKED = -1, /* keeps the kart it has and catches no other */
    ITEMTRACK_OFF = 0,     /* no slot */
    ITEMTRACK_OPEN = 1     /* catches the kart that comes into its reach */
};

/* The item work area (ItemObject::work) as the generic item code and the
 * item kinds without a work type of their own use it. Every kind keeps the
 * shared slots (timers, contact, owner/driver/target, launch, alias) at
 * these offsets; the unions hold what the other slots mean per kind and
 * state. The kinds with their own type (GreenShellWork etc.) agree with
 * this layout. */
typedef struct ItemWorkCommon ItemWorkCommon;
struct ItemWorkCommon {
    /* 0x000 */ union {
        unsigned char directHit;  /* hits again when the rebound ends */
        unsigned char attached;   /* time bomb, handle and dizzy germs: stuck to the kart */
        unsigned char launched;   /* thrown, no longer in the hand */
        unsigned char used;       /* the item button was pressed */
        unsigned char count;      /* Tarai: falls left */
        unsigned char screens;    /* Rarry X: smoke screens laid */
        unsigned char wallHitsLeft;  /* egg: walls it bounces off before it breaks */
        unsigned char contents;   /* Nazo no Tamago: what the egg holds */
        unsigned char blinking;   /* Petit Monster: which pair of eyes shows */
        unsigned char kind;       /* shell pile piece: kind of the item it broke from */
        unsigned char matrixEnabled;  /* the tick hands the sprite its matrix */
    };
    /* 0x001 */ unsigned char reboundHit;  /* directHit of the kinds that keep 0x00 for something else */
    /* 0x002 */ unsigned char bounces;  /* wall bounces left */
    /* 0x003 */ unsigned char pad_003;
    /* 0x004 */ unsigned int timers[4];
    /* 0x014 */ union {
        float groundY;  /* thrown or dropped: height above the ground */
        float tether;   /* being pulled into the kart hit: progress */
        float t;        /* blend, 0..1 */
        float angle;
        float spin;     /* shell pile piece: tumble speed */
        float height;   /* rising or falling: offset added to the position */
        float size;     /* Pooka: grows to 5; the scale is size times growRatio or scaleRatio */
        float vy;       /* flying off after a hit: vertical speed */
        float frame;    /* the sprite animation's frame when it was set */
        float wallYaw;     /* pie: the way the wall it hit faces */
        float splatSpeed;  /* pie: how fast it hit the ground */
    };
    /* 0x018 */ union {
        float tetherScale;
        float phase;    /* swing, sway or turn angle */
        float heading;  /* shell pile piece: the way it flew off */
        float lift;     /* hop over the kart hit: height */
        float turnRate; /* spinning down: turn per frame */
        float step;     /* blend step per frame (for t) */
        float turnBlend;  /* Wanwan: turn to the probed heading, 0..1 */
        float animSpeed;  /* speed passed to the effect's animation, 0..1 */
        /* Pooka, which keeps its size in 0x14 */
        float floorY;      /* height of the ground below it */
        float flown;       /* Item_FollowGround: current height */
        float pull;        /* being pulled into the kart hit: progress */
        float growRatio;   /* scale relative to size */
    };
    /* 0x01C */ union {
        float scaleRatio;  /* Pooka: scale relative to size */
        float speed;
        float gravity;  /* that hop: vertical speed */
    };
    /* 0x020 */ union {
        float tornadoWidth;  /* tornado: factor on its radius */
        float wobble;  /* swing phase (TaraiItem) */
    };
    /* 0x024 */ int seCh;  /* looping SE channel, -1 = none */
    /* 0x028 */ unsigned char pad_028[0x8];
    /* 0x030 */ int rollSeCh;  /* rolling SE channel, -1 = none */
    /* 0x034 */ Vec anchor;  /* launch point; offset from the kart it follows */
    /* 0x040 */ Vec vel;
    /* 0x04C */ union {
        struct DrawEffect *fx;  /* DrawEffect following the item */
        struct DrawEffect *effect;
    };
    /* 0x050 */ unsigned char pad_050[0xC];
    /* 0x05C */ union {
        struct ItemObject *child;  /* second item object (bomb: its explosion) */
        struct ItemObject *children[2];  /* Gabyou: its two child objects */
    };
    /* 0x064 */ unsigned char pad_064[0x18];
    /* 0x07C */ union {
        KartDriver *homing;  /* kart the item homes on, 0 = none (ItemObject_SetHomingTarget) */
        unsigned int wallResponse;  /* ItemObject::CheckWallCollision: how a wall hit is answered */
        int counter;  /* cleared when the Onchi Speaker is deflected */
    };
    /* 0x080 */ unsigned char pad_080[0x4];
    /* 0x084 */ int raceSlot;          /* the item's slot in the race context, -1 = none */
    /* 0x088 */ signed char trackState;  /* ItemTrackState */
    /* 0x089 */ unsigned char pad_089[0x3];
    /* 0x08C */ unsigned int hitCooldown;
    /* 0x090 */ signed char active;
    /* 0x091 */ unsigned char pad_091[0x3];
    /* 0x094 */ int ownerSlot;  /* race-context index supplied by the kart that used the item */
    /* 0x098 */ KartDriver *driver;
    /* 0x09C */ KartDriver *target;
    /* 0x0A0 */ signed char launch;  /* enum ItemLaunch */
    /* 0x0A1 */ unsigned char pad_0A1[0x3];
    /* 0x0A4 */ Vec dir;
    /* 0x0B0 */ float mtx[4][4];  /* impact ring: its world matrix */
    /* 0x0F0 */ signed char aliased;  /* hits as another kind */
    /* 0x0F1 */ unsigned char pad_0F1[0x3];
    /* 0x0F4 */ int aliasKind;  /* that kind, 0 or 0xFF = from the alias table */
    void SetAliased(unsigned char on) { aliased = on; }
    /* An item that another one leaves behind counts as used by the same kart.
     * Templates, because several items have a work struct of their own. */
    template <class Work> void SetUserFrom(const Work &from) { ownerSlot = from.ownerSlot; driver = from.driver; }
    /* And as the same alias of its kind. */
    template <class Work> void SetAliasFrom(const Work &from) { SetAliased(from.aliased); aliasKind = from.aliasKind; }
    void StopRollSE();
    void DropChildren();
    void StopBarrelRollSE();
};

#endif /* GAME_TYPES_ITEMWORKCOMMON_H */
