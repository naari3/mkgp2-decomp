#ifndef GAME_CONFETTIFIELD_H
#define GAME_CONFETTIFIELD_H

/* game/ConfettiField.cpp: the confetti drawn over the result screens. Its
 * class is game/types/ConfettiField.h; the callers reach its Update, Draw
 * and destructor through these C names and pass the field as void *. */

#ifdef __cplusplus
extern "C" {
#endif

void ConfettiField_Update(void *p);
void ConfettiField_Draw(void *p);
void ConfettiField_dtor(void *p, int flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CONFETTIFIELD_H */
