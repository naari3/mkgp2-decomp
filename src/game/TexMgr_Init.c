/* TexMgr_Init
 *
 * 0x801F93F8 (size 0x84). Fills a TextManager (types/TextManager.h):
 *   - 6 leading floats (3 zeros, 2 ones, 1 zero)
 *   - 3 ints (0, 0, -1)
 *   - 512-byte 0xFF fill (memset)
 *   - tail (float 0.0, int 0, float 0.0)
 *
 * Singleton SDA2 constants lbl_806DA76C (= 0.0f) and lbl_806DA770 (= 1.0f)
 * are shared sda21 floats.
 *
 * Has extab/extabindex entry (extab @ 0x800176C0, extabindex @ 0x800290A8);
 * #pragma exceptions on lets CW auto-emit the singleton entries to keep
 * layout aligned with target.
 */

#include "game/types/TextManager.h"

extern void *memset(void *dst, int c, unsigned int n);

extern const float lbl_806DA76C;  /* = 0.0f */
extern const float lbl_806DA770;  /* = 1.0f */

#pragma exceptions on
void TexMgr_Init(void *self) {
    TextManager *t = (TextManager *)self;

    t->x = lbl_806DA76C;
    t->y = lbl_806DA76C;
    t->cursorX = lbl_806DA76C;
    t->scaleX = lbl_806DA770;
    t->scaleY = lbl_806DA770;
    t->font = 0;
    t->angle = lbl_806DA76C;
    t->align = 0;
    t->color = -1;
    memset(t->glyphs, 0xFFFF, 0x200);
    t->z = lbl_806DA76C;
    t->mode = 0;
    t->advance = lbl_806DA76C;
}
