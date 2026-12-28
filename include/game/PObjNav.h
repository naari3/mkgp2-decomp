#ifndef GAME_POBJNAV_H
#define GAME_POBJNAV_H
/* The pobj.h accessor, null-safe like DObjNav.h's of dobj.h. The includer has
 * HSD_PObj already. */

#ifdef __cplusplus
extern "C" {
#endif

static inline HSD_PObj *HSD_PObjGetNext(HSD_PObj *pobj)
{
    return pobj != 0 ? pobj->next : 0;
}

#ifdef __cplusplus
}
#endif

#endif /* GAME_POBJNAV_H */
