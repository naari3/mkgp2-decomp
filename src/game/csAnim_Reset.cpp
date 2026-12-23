/*
 * clCSAnim (csAnim.cpp): out-of-line Reset, 0x8013BA78.
 * See csAnim.cpp; the same body is inlined into the callers there.
 */

#include "game/types/clCSAnim.h"
extern "C" {

void CSAnim_Reset(struct clCSAnim *n) {
    n->flags = 2;
    n->frame = 0;
    n->index = 0;
}
} /* extern "C" */
