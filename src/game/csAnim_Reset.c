/*
 * clCSAnim (csAnim.cpp): out-of-line Reset, 0x8013BA78.
 * See csAnim.c; the same body is inlined into the callers there.
 */

#pragma cplusplus on
#include "game/types/clCSAnim.h"
#pragma cplusplus reset

void CSAnim_Reset(struct clCSAnim *n) {
    n->flags = 2;
    n->frame = 0;
    n->index = 0;
}
