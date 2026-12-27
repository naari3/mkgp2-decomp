#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_TEXP_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_TEXP_H

/* Declarations of this unit's functions that other units call (with
 * the definitions' types; the enums are written as int). */
struct HSD_TExp;
struct HSD_TObj;


#ifdef __cplusplus
extern "C" {
#endif

void HSD_TExpAlphaIn(struct HSD_TExp *texp, int sel_a, struct HSD_TExp *exp_a, int sel_b, struct HSD_TExp *exp_b, int sel_c, struct HSD_TExp *exp_c, int sel_d, struct HSD_TExp *exp_d);
void HSD_TExpAlphaOp(struct HSD_TExp *texp, int op, int bias, int scale, unsigned char clamp);
struct HSD_TExp *HSD_TExpCnst(void *val, int comp, int type, struct HSD_TExp **texp_list);
void HSD_TExpColorIn(struct HSD_TExp *texp, int sel_a, struct HSD_TExp *exp_a, int sel_b, struct HSD_TExp *exp_b, int sel_c, struct HSD_TExp *exp_c, int sel_d, struct HSD_TExp *exp_d);
void HSD_TExpColorOp(struct HSD_TExp *texp, int op, int bias, int scale, unsigned char clamp);
void HSD_TExpOrder(struct HSD_TExp *texp, struct HSD_TObj *tex, int chan);
struct HSD_TExp *HSD_TExpTev(struct HSD_TExp **texp_list);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_TEXP_H */
