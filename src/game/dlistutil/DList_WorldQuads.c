#pragma push
#pragma use_lmw_stmw on
#include "game/types/size_t.h"
#include "game/types/gx_data.h"
#include <game/dlistutil_extract_private.h>

static inline unsigned char ReadQuadPosition(unsigned char *p, Vec *out, DListVtxEntry *entries) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!entries[i].desc || entries[i].desc->attr == 0xff) break;
        if (entries[i].desc->attr == 9) {
            unsigned int index;
            float *src;
            if (g_dlistVtxAttrs[i].desc->type == 3)
                index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            else
                index = *(unsigned char *)(p + g_dlistVtxAttrs[i].offset);
            src = g_dlistVtxAttrs[i].desc->array;
            src += index * (g_dlistVtxAttrs[i].desc->stride / 4);
            out->x = GXDATA_F32(src);
            out->y = GXDATA_F32(src + 1);
            out->z = GXDATA_F32(src + 2);
            return 1;
        }
    }
    return 0;
}

static inline DListQuad *QuadAtOffset(DListQuad *out, int offset) {
    return (DListQuad *)((unsigned char *)out + offset);
}

static inline void ShiftWindow(Vec *older, Vec *newer, Vec *head, unsigned char *p) {
    /* fakematch: the pointer-sized conversion lets MWCC fold the load into the stack frame. */
#ifdef __MWERKS__
    head->x = *(float *)(size_t)&head[1];
#else
    head->x = head[1].x;
#endif
    head->y = older->y;
    head->z = older->z;
    older->x = newer->x;
    older->y = newer->y;
    older->z = newer->z;
    ReadQuadPosition(p, head + 2, g_dlistVtxAttrs);
}

int fn_80184928(HSD_JObj *jobj, DListPObj *pobj, DListQuad *out) {
    /* Scalarizing the strip index gives it a lifetime distinct from the quad index. */
    struct { int index; } strip;
    Vec pos[4];
    DListQuad *dest;
    int quadIndex;
    int n;
    unsigned char *p;
    int count;
    int offset;
    MtxPtr matrix;
    Vec *newer;
    Vec *older;
    Vec *dst;
    unsigned char *end;
    void *base;
    unsigned int size;
    int primitive;
    int half;

    if (!jobj || !pobj) return 0;
    if (!out) return 0;
    DListGetMatrix(jobj);
    matrix = ((DListJObjMatrixView *)jobj)->matrix;
    base = pobj->display;
    p = (unsigned char *)base;
    end = (unsigned char *)base + pobj->n_display * 32;
    count = 0;
    offset = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (!g_dlistVtxSize) return 0;
    newer = &pos[2];
    older = &pos[1];
    while (p < end) {
        size = DListCmdSize(p);
        if (size) { p += size; continue; }
        primitive = *p & 0xf8;
        n = GXDATA_U16(p + 1);
        p += 3;
        if (primitive != 0x80 && primitive != 0x98) {
            p += g_dlistVtxSize * n;
            continue;
        }
        half = 0;
        if (primitive == 0x98) {
            dst = pos;
            for (strip.index = 0; strip.index < n; ++strip.index) {
                if (strip.index < 3) {
                    ReadQuadPosition(p, dst, g_dlistVtxAttrs);
                } else {
                    ShiftWindow(older, newer, pos, p);
                }
                if (strip.index >= 2) {
                    if (!half) {
                        PSMTXMultVec(matrix, &pos[0], &QuadAtOffset(out, offset)->vertex[0]);
                        PSMTXMultVec(matrix, &pos[1], &QuadAtOffset(out, offset)->vertex[1]);
                        PSMTXMultVec(matrix, &pos[2], &QuadAtOffset(out, offset)->vertex[3]);
                        half = 1;
                    } else {
                        PSMTXMultVec(matrix, &pos[2], &QuadAtOffset(out, offset)->vertex[2]);
                        ++count;
                        half = 0;
                        offset += sizeof(DListQuad);
                        if (count >= 6) return 1;
                    }
                }
                p += g_dlistVtxSize;
                /* The stream index keeps advancing after the strip's three initial positions. */
                dst = (Vec *)((size_t)dst + sizeof(*dst));
            }
        } else {
            dest = QuadAtOffset(out, offset);
            /* Reuse the display-list base after its initial range has ended. */
            base = g_dlistVtxAttrs;
            for (quadIndex = 0; quadIndex < n; ++quadIndex) {
                half = quadIndex & 3;
                ReadQuadPosition(p, &pos[half], (DListVtxEntry *)base);
                if (half == 3) {
                    PSMTXMultVec(matrix, &pos[0], &dest->vertex[0]);
                    PSMTXMultVec(matrix, &pos[1], &dest->vertex[1]);
                    PSMTXMultVec(matrix, &pos[2], &dest->vertex[2]);
                    PSMTXMultVec(matrix, &pos[3], &dest->vertex[3]);
                    ++count;
                    dest++;
                    offset += sizeof(DListQuad);
                    if (count >= 6) return 1;
                }
                p += g_dlistVtxSize;
            }
        }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

static inline MtxPtr DListQuadMatrix(HSD_JObj *jobj) {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    if (jobj && DListMatrixDirty(jobj)) HSD_JObjSetupMatrixSub(jobj);
    return (MtxPtr)&jobj->_pad_1c[0x28];
}

int DList_GetWorldQuads(HSD_JObj *jobj, DListPObj *pobj, DListQuadInfo *out, int capacity) {
    Vec pos[4];
    unsigned char *end;
    DListQuadInfo *quad;
    int primitive;
    int used;
    int n;
    unsigned char *p;
    int count;
    int j;
    unsigned int size;
    unsigned char *start;

    if (!jobj || !pobj) return 0;
    if (!out || capacity <= 0) return 0;
    {
        start = pobj->display;
        p = start;
        end = start + pobj->n_display * 32;
        used = 0;
        count = 0;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p < end) {
            size = DListCmdSize(p);
            if (size) { p += size; continue; }
            n = GXDATA_U16(p + 1);
            primitive = *p & 0xf8;
            p += 3;
            if (n < 4 || (primitive != 0x80 && primitive != 0x98)) {
                p += g_dlistVtxSize * n;
                continue;
            }
            for (j = 0; j < n; ++j) {
                DListGetPosition(p, &pos[used++]);
                if (used >= 4) {
                    if (primitive == 0x98) {
                        MtxPtr matrix = DListQuadMatrix(jobj);
                        quad = &out[count];
                        PSMTXMultVec(matrix, &pos[0], &quad->vertex[0]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[1], &quad->vertex[1]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[2], &quad->vertex[3]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[3], &quad->vertex[2]);
                        quad->flags = 0;
                        quad->value1 = lbl_806D927C;
                        quad->value2 = lbl_806D927C;
                        ++count;
                        used = 0;
                        if (count >= capacity) return count;
                    } else if (primitive == 0x80) {
                        MtxPtr matrix = DListQuadMatrix(jobj);
                        quad = &out[count];
                        PSMTXMultVec(matrix, &pos[0], &quad->vertex[0]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[1], &quad->vertex[1]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[2], &quad->vertex[2]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[3], &quad->vertex[3]);
                        quad->flags = 0;
                        quad->value1 = lbl_806D927C;
                        quad->value2 = lbl_806D927C;
                        ++count;
                        used = 0;
                        if (count >= capacity) return count;
                    }
                }
                p += g_dlistVtxSize;
            }
            used = 0;
        }
        return count;
    }
}
#pragma pop

