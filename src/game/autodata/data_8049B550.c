/* .data 0x8049B550..0x8049B5C8: what is left of clFlowBtPlease.cpp's weak
 * tables. The original unit defined nsMenuUtil::clStringNode, clSpriteNode
 * and clFilterNode inline; mwld zero-filled their dropped vtables in place
 * and kept each base list {clMenuNode's type_info, 0, 0}. The last 0x18
 * bytes are zero as well (a fourth dropped table, without a base list).
 * game/clFlowBtPlease.cpp declares the classes keyed elsewhere, so the
 * leftovers are spelled out here (docs/notes/rtti_classes.md,
 * "clFlowBtPlease"). lbl_806CFE88 is clMenuNode's type_info record of
 * that unit. */
#include "game/autodata.h"

extern char lbl_806CFE88[];

#pragma explicit_zero_data on   /* zero-initialised objects stay in the data section */
#pragma force_active on

void *lbl_8049B550[30] = {
    (void *)&lbl_806CFE88, 0, 0,    /* clStringNode base list */
    0, 0, 0, 0, 0,                  /* clStringNode __vt__9clCGameKP, zero-filled */
    (void *)&lbl_806CFE88, 0, 0,    /* clSpriteNode base list */
    0, 0, 0, 0, 0,                  /* clSpriteNode __vt__9clCGameKP, zero-filled */
    (void *)&lbl_806CFE88, 0, 0,    /* clFilterNode base list */
    0, 0, 0, 0, 0,                  /* clFilterNode __vt__9clCGameKP, zero-filled */
    0, 0, 0, 0, 0, 0
};

#pragma force_active reset
