#ifndef GAME_TYPES_KARTANIMID_H
#define GAME_TYPES_KARTANIMID_H

/* A kart driver's animations (KartDriver::parts, currentState, the state
 * argument of SetAnimState): the index into a character's animation file
 * list (CharacterData::anims, e.g. wario_handle_dat in clGame.cpp, the only
 * list with every slot filled). Named after those files: KARTANIM_JUMP is
 * "<chara>_jump.dat". FART / PICK are Wario's item variants of the slot
 * before them, ITEM_ the variants while holding an item, PA / GOO the open
 * and closed hand. TAMB_* are the steering poses (centre, left, right).
 * The groups of five (HANDLE, TAMB_CEN, TAMB_L, TAMB_R, ...) go empty hands,
 * open hand, fist, FART, PICK: SetAnimState and ItemStateMachine add
 * KartDriver::holdPose to the group's first slot. */
enum KartAnimId {
    KARTANIM_NONE = -1,
    KARTANIM_HANDLE = 0,
    KARTANIM_ITEM_HANDLE,
    KARTANIM_ITEM_HANDLE_2,
    KARTANIM_FART_HANDLE,
    KARTANIM_PICK_HANDLE,
    KARTANIM_TAMB_CEN = 5,
    KARTANIM_ITEM_PA_TAMB,
    KARTANIM_ITEM_GOO_TAMB,
    KARTANIM_FART_TAMB_CEN,
    KARTANIM_PICK_TAMB_CEN,
    KARTANIM_TAMB_L = 10,
    KARTANIM_ITEM_PA_TAMB_L,
    KARTANIM_ITEM_GOO_TAMB_L,
    KARTANIM_FART_TAMB_L,
    KARTANIM_PICK_TAMB_L,
    KARTANIM_TAMB_R = 15,
    KARTANIM_ITEM_PA_TAMB_R,
    KARTANIM_ITEM_GOO_TAMB_R,
    KARTANIM_FART_TAMB_R,
    KARTANIM_PICK_TAMB_R,
    KARTANIM_DAMAGE = 20,
    KARTANIM_HIT_L,
    KARTANIM_HIT_R,
    KARTANIM_ITEM_ATTACK,       /* 0x17: throw forward */
    KARTANIM_JUMP,
    KARTANIM_ITEM_JUMP,
    KARTANIM_FART_JUMP,
    KARTANIM_PICK_JUMP,
    KARTANIM_ITEM_B_ATTACK,     /* 0x1C: throw backward */
    KARTANIM_TURBO_LV1,
    KARTANIM_ITEM_TURBO_LV1 = 30,
    KARTANIM_BRAKE,
    KARTANIM_ITEM_BRAKE,
    KARTANIM_SURPRISE,
    KARTANIM_ITEM_SURPRISE,
    KARTANIM_FART_SURPRISE,
    KARTANIM_PICK_SURPRISE,
    KARTANIM_JOY,
    KARTANIM_ABSORPTION,
    KARTANIM_BAZOOKA,
    KARTANIM_HAMMER = 40,
    KARTANIM_TAKE,
    KARTANIM_WIN,
    KARTANIM_LOSES,
    KARTANIM_HIT_THUNDER,
    KARTANIM_BIYOYONPUNCH,
    KARTANIM_ITEM_EAT,
    KARTANIM_FART_ATTACK,
    KARTANIM_CONGA,     /* only Donkey Kong has it (donkey_conga.dat) */
    KARTANIM_COUNT = 49
};

/* The driver's hand on show: one of the model's joints chara_*_hand_goo,
 * _pa and _fin (the fist, the open hand, the finger). */
enum HandPose {
    HANDPOSE_GOO = 0,
    HANDPOSE_PA = 1,
    HANDPOSE_FIN = 2
};

/* KartDriver::holdPose: how the driver holds the current item, the offset
 * added to the first slot of a group of five KartAnimId poses. */
enum KartHoldPose {
    HOLDPOSE_EMPTY = 0, /* empty hands */
    HOLDPOSE_PA = 1,    /* open hand (items with ItemClassRow::gripped 0) */
    HOLDPOSE_GOO = 2,   /* fist */
    HOLDPOSE_FART = 3,  /* Wario's fart, DK's jumbo banana, Yoshi's tongue */
    HOLDPOSE_PICK = 4   /* Wario's nose bomb */
};

#endif /* GAME_TYPES_KARTANIMID_H */
