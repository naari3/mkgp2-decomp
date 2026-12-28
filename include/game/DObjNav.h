#ifndef GAME_DOBJNAV_H
#define GAME_DOBJNAV_H
/* The dobj.h accessors, null-safe like JObjNav.h's of jobj.h. A header of
 * its own as in sysdolphin: in clNormal3D.cpp the out-of-line copy of
 * HSD_DObjGetNext stands behind those of the jobj.h functions, and -sym on
 * files each header's functions separately. The includer has HSD_DObj already,
 * from game/types/HSD_DObj.h or sysdolphin's dobj.h. */

#ifdef __cplusplus
extern "C" {
#endif

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj)
{
    return dobj != 0 ? dobj->next : 0;
}

static inline HSD_MObj *HSD_DObjGetMObj(HSD_DObj *dobj)
{
    return dobj != 0 ? dobj->mobj : 0;
}

static inline HSD_PObj *HSD_DObjGetPObj(HSD_DObj *dobj)
{
    return dobj != 0 ? dobj->pobj : 0;
}

#ifdef __cplusplus
}
#endif

#endif /* GAME_DOBJNAV_H */
