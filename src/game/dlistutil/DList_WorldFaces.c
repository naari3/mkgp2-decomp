#pragma push
#pragma use_lmw_stmw on
#include "game/types/gx_data.h"
#include "game/DListGeometryPrivate.h"

static inline float (*FaceMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    SetupMatrix(jobj);
    return (float (*)[4])&jobj->_pad_1c[0x28];
}

/* Extract world-space faces, reversing winding and alternating strip parity. */
int DList_GetWorldFaces(HSD_JObj *jobj, DListPObj *pobj, DListFace *faces, int capacity) {
    unsigned int size;
    DListVec v[4];
    DListFace *face;
    int primitive;
    int n;
    int collected;
    int needed;
    int parity;
    unsigned char *end;
    unsigned char *p;
    int count;
    unsigned char *display;
    int i;
    if (!jobj || !pobj) return 0;
    if (!faces || capacity <= 0) return 0;
    display = pobj->display;
    p = display;
    end = display + pobj->n_display * 32;
    count = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) return 0;
    while (p < end) {
        size = CmdSize(p);
        if (size) { p += size; continue; }
        primitive = *p & 0xf8;
        n = GXDATA_U16(p + 1);
        p += 3;
        switch (primitive) {
        case 0x90: needed = 3; break;
        case 0x98: needed = 3; break;
        case 0x80: needed = 4; break;
        default: needed = 0; break;
        }
        if (n < needed || needed == 0) { p += g_dlistVtxSize * n; continue; }
        collected = 0;
        parity = 0;
        for (i = 0; i < n; ++i) {
            ReadPosition(p, &v[collected++]);
            if (collected >= needed) {
                face = &faces[count];
                switch (primitive) {
                case 0x90:
                    PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[2]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[1]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                    collected = 0;
                    face->count = 3;
                    break;
                case 0x98:
                    if (parity == 0) {
                        PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[2]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[1]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                        face->count = 3;
                        parity = 1;
                    } else {
                        PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[1]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[2]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                        face->count = 3;
                        parity = 0;
                    }
                    collected = 2;
                    v[0].x = v[1].x; v[0].y = v[1].y; v[0].z = v[1].z;
                    v[1].x = v[2].x; v[1].y = v[2].y; v[1].z = v[2].z;
                    break;
                case 0x80:
                    PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[3]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[2]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[1]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[3], &face->v[0]);
                    collected = 0;
                    face->count = 4;
                    break;
                }
                ++count;
                if (count >= capacity) return count;
            }
            p += g_dlistVtxSize;
        }
    }
    return count;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

static inline float (*QuadMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    SetupMatrix(jobj);
    return (float (*)[4])&jobj->_pad_1c[0x28];
}

static inline void QuadReadPosition(unsigned char *p, DListVec *out) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr == 255) break;
        if (g_dlistVtxAttrs[i].desc->attr == 9) {
            DListVtxDesc *desc;
            unsigned int index;
            float *v;
            if (g_dlistVtxAttrs[i].desc->type == 3) index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            else index = *(unsigned char *)(p + g_dlistVtxAttrs[i].offset);
            desc = g_dlistVtxAttrs[i].desc;
            v = desc->array;
            v += index * (desc->stride / 4);
            out->x = GXDATA_F32(v); out->y = GXDATA_F32(v + 1); out->z = GXDATA_F32(v + 2);
            break;
        }
    }
}

/* Return the first quad, accepting quads and four vertices of a strip. */
int DList_GetWorldQuad(HSD_JObj *jobj, DListPObj *pobj,
                  DListVec *a, DListVec *b, DListVec *c, DListVec *d) {
    DListVec v[4];
    unsigned int collected;
    unsigned char *display, *p, *end;
    unsigned int size, primitive, n, i;
    if (!jobj || !pobj) return 0;
    if (!a || !b || !c || !d) return 0;
    display = pobj->display;
    end = display + pobj->n_display * 32;
    p = display;
    collected = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) return 0;
    while (p < end) {
        size = CmdSize(p);
        if (size) { p += size; continue; }
        n = GXDATA_U16(p + 1);
        primitive = *p & 0xf8;
        p += 3;
        if (n < 4) { p += g_dlistVtxSize * n; continue; }
        for (i = 0; i < n; ++i) {
            if (collected < 4) {
                QuadReadPosition(p, &v[collected]);
                ++collected;
            }
            p += g_dlistVtxSize;
        }
        if (collected == 4) {
            switch (primitive) {
            case 0x80:
                PSMTXMultVec(QuadMatrix(jobj), &v[0], a);
                PSMTXMultVec(QuadMatrix(jobj), &v[1], b);
                PSMTXMultVec(QuadMatrix(jobj), &v[2], c);
                PSMTXMultVec(QuadMatrix(jobj), &v[3], d);
                return 1;
            case 0x98:
                PSMTXMultVec(QuadMatrix(jobj), &v[0], a);
                PSMTXMultVec(QuadMatrix(jobj), &v[1], b);
                PSMTXMultVec(QuadMatrix(jobj), &v[2], d);
                PSMTXMultVec(QuadMatrix(jobj), &v[3], c);
                return 1;
            case 0x90: case 0xa0: case 0xa8: case 0xb0: case 0xb8: break;
            }
        }
        collected = 0;
    }
    return 0;
}
#pragma pop

