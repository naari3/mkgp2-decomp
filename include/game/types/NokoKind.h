#ifndef GAME_TYPES_NOKOKIND_H
#define GAME_TYPES_NOKOKIND_H

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
/* NokoNoko::state and NokoKind::state. States below NOKO_KNOCKED are alive
 * and come from the behaviour tables; a hit knocks one flying, and after
 * 60 frames it is gone. NOKO_STATE_END ends a behaviour table. */
enum NokoState {
    NOKO_STATE_END = -1,
    NOKO_STAND = 0,
    NOKO_TURN = 1,
    NOKO_WALK = 2,
    NOKO_RUN = 3,
    NOKO_KNOCKED = 4,
    NOKO_GONE = 5
};

/* NokoNoko::model, model2 and NokoKind::model: index into g_nokonokoModels. */
enum NokoModel {
    NOKO_MODEL_NONE = -1,
    NOKO_MODEL_STAND = 0,
    NOKO_MODEL_WALK = 1,
    NOKO_MODEL_RUN = 2,
    NOKO_MODEL_KNOCKED = 3
};

/* One step of a Koopa Troopa behaviour table (g_nokoNokoKindTables): what
 * it does, with which model, for how many frames; NOKO_STATE_END ends one. */
typedef struct NokoKind NokoKind;
struct NokoKind {
    /* 0x000 */ int state;  /* NokoState */
    /* 0x004 */ int model;  /* NokoModel */
    /* 0x008 */ int timer;  /* frames this step lasts */
    /* 0x00C */ float speed;
    /* 0x010 */ float turnRate;
};

#endif /* GAME_TYPES_NOKOKIND_H */
