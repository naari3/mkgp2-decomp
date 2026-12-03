#pragma push
#pragma use_lmw_stmw on
#include "game/types/gx_data.h"
#include "game/DListBoundsPrivate.h"
static inline unsigned char ReadBoundsPosition(unsigned char *p, BoundsVec *out) {
    int i;
    for (i=0;i<22;++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr==255) break;
        if (g_dlistVtxAttrs[i].desc->attr==9) {
            VtxAttrEntry *entry=&g_dlistVtxAttrs[i];
            VtxDesc *d=entry->desc;
            unsigned int index;
            float *v;
            if (d->type==3) index=GXDATA_U16(p+entry->offset);
            else index=p[entry->offset];
            v=d->array;
            v+=index*(d->stride/4);
            out->x=GXDATA_F32(v);out->y=GXDATA_F32(v + 1);out->z=GXDATA_F32(v + 2);
            return 1;
        }
    }
    return 0;
}
static inline void ExtendBounds(BoundsVec *lo, BoundsVec *hi, BoundsVec *v) {
    if (0.0f==lo->x && 0.0f==lo->y && 0.0f==lo->z &&
        0.0f==hi->x && 0.0f==hi->y && 0.0f==hi->z) {
        lo->x=v->x; lo->y=v->y; lo->z=v->z;
        hi->x=v->x; hi->y=v->y; hi->z=v->z;
    } else {
        if (v->x<lo->x) lo->x=v->x;
        if (v->y<lo->y) lo->y=v->y;
        if (v->z<lo->z) lo->z=v->z;
        if (v->x>hi->x) hi->x=v->x;
        if (v->y>hi->y) hi->y=v->y;
        if (v->z>hi->z) hi->z=v->z;
    }
}
int DObj_GetBoundingSphere(HSD_JObj *j, HSD_DObj *d, BoundsVec *out, float *radius) {
    const char *messages=lbl_80376F60;
    BoundsVec v=*(const BoundsVec *)(messages+0x0c);
    BoundsVec lo=*(const BoundsVec *)(messages+0x18);
    BoundsVec hi=*(const BoundsVec *)(messages+0x24);
    BoundsVec center=*(const BoundsVec *)(messages+0x30);
    HSD_PObj *pobj;
    unsigned char *p, *end;
    unsigned int size,n,i;
    float sq, r;
    pobj=d ? d->pobj : 0;
    if (!pobj) return 0;
    for (;pobj;pobj=pobj->next) {
        p=pobj->display;
        end=p+pobj->n_display*32;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p<end) {
            size=CmdSize(p,messages);
            if (size) { p+=size; continue; }
            n=GXDATA_U16(p+1);
            p+=3;
            for (i=0;i<n;++i) {
                if (ReadBoundsPosition(p,&v)) ExtendBounds(&lo,&hi,&v);
                p+=g_dlistVtxSize;
            }
        }
    }
    center.x=lbl_806D9264*(hi.x+lo.x);
    center.y=lbl_806D9264*(hi.y+lo.y);
    center.z=lbl_806D9264*(hi.z+lo.z);
    if (j) {
        if (j->flags & 0xe00) switch (j->flags & 0xe00) {
        case 0x200: center.x=lbl_806D927C; center.y=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x400: center.x=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x600: center.y=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x800: center.x=lbl_806D927C; center.y=lbl_806D927C; break;
        }
        SetupMatrix(j); PSMTXMultVec(&j->_pad_1c[0x28],&center,&center);
        SetupMatrix(j); PSMTXMultVec(&j->_pad_1c[0x28],&lo,&lo);
        SetupMatrix(j); PSMTXMultVec(&j->_pad_1c[0x28],&hi,&hi);
    }
    Vec3_Subtract(&lo,&center,&lo);
    Vec3_Subtract(&hi,&center,&hi);
    sq=PSVECSquareMag(&lo);
    if (PSVECSquareMag(&hi)>sq) r=Vec3_Magnitude(&hi);
    else r=Vec3_Magnitude(&lo);
    if (out) { out->x=center.x;out->y=center.y;out->z=center.z; }
    if (radius) *radius=r;
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DObj_ExtendBounds(HSD_JObj *j, HSD_DObj *d, BoundsVec *lo, BoundsVec *hi) {
    const char *messages=lbl_80376F60;
    BoundsVec v;
    HSD_PObj *pobj;
    unsigned int n;
    unsigned char *p, *end;
    unsigned int size, i;
    if (!d || !lo || !hi) return 0;
    v=*(const BoundsVec *)messages;
    pobj=d ? d->pobj : 0;
    if (!pobj) return 0;
    for (; pobj; pobj=pobj->next) {
        p=pobj->display;
        end=p+pobj->n_display*32;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p<end) {
            size=CmdSize(p,messages);
            if (size) { p+=size; continue; }
            n=GXDATA_U16(p+1);
            p+=3;
            for (i=0;i<n;++i) {
                if (ReadBoundsPosition(p,&v)) {
                    if (j) {
                        SetupMatrix(j);
                        PSMTXMultVec(&j->_pad_1c[0x28],&v,&v);
                    }
                    Extend(lo,hi,&v);
                }
                p+=g_dlistVtxSize;
            }
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
/* The tree links, which the partial sysdolphin header leaves out. */
typedef struct JObjLinks {
    char pad[8];
    struct JObjLinks *next, *parent, *child;
} JObjLinks;
typedef struct DObjLinks {
    void *parent;
    struct DObjLinks *next;
} DObjLinks;
static inline JObjLinks *GetChild(JObjLinks *p) { return p == 0 ? 0 : p->child; }
static inline JObjLinks *GetNext(JObjLinks *p) { return p == 0 ? 0 : p->next; }
static inline JObjLinks *GetParent(JObjLinks *p) { return p == 0 ? 0 : p->parent; }
static inline DObjLinks *DNext(DObjLinks *p) { return p ? p->next : 0; }
int JObjTree_GetBounds(JObjLinks *root, BoundsVec *min, BoundsVec *max) {
    JObjLinks *jobj;
    DObjLinks *dobj;
    int depth;
    JObjLinks *next;
    if (!root) return 0;
    jobj = root;
    depth = 0;
    while (jobj) {
        if (!(HSD_JObjGetFlags((HSD_JObj *)jobj) & 0x10)) {
            for (dobj=(DObjLinks *)HSD_JObjGetDObj((HSD_JObj *)jobj); dobj; dobj=DNext(dobj))
                DObj_ExtendBounds((HSD_JObj *)jobj,(HSD_DObj *)dobj,min,max);
            if (!(HSD_JObjGetFlags((HSD_JObj *)jobj) & 0x1000)) {
                next=GetChild(jobj);
                if (next) { ++depth; goto advance; }
            }
        }
        if (depth > 0) {
            next=GetNext(jobj);
            if (next) goto advance;
        }
        do {
            next=GetParent(jobj);
            --depth;
            if (!next) break;
            jobj=next;
            next=GetNext(jobj);
        } while (!next);
        if (depth <= 0) break;
advance:
        jobj=next;
    }
    return 1;
}
#pragma pop

