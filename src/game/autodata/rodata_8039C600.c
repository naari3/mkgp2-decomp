/* .rodata 0x8039C600..0x8039C658: the tail of clFlowBtPlease.cpp's string pool.
 * The original unit defined the row classes nsMenuUtil::clStringNode,
 * clSpriteNode and clFilterNode inline, so it emitted their weak tables and
 * pooled their names; mwld dropped the tables (other units' copies win) but
 * kept the pool. game/clFlowBtPlease.cpp declares the classes keyed elsewhere,
 * so the names are spelled out here (docs/notes/rtti_classes.md,
 * "clFlowBtPlease"). */
#include "game/autodata.h"

#pragma force_active on

const struct {
    char stringNode[28];
    char spriteNode[28];
    char filterNode[28];
    int end;
} lbl_8039C600 = {
    "nsMenuUtil::clStringNode",
    "nsMenuUtil::clSpriteNode",
    "nsMenuUtil::clFilterNode",
    0
};

#pragma force_active reset
