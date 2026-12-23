#ifndef GAME_TYPES_CSANIMKEY_H
#define GAME_TYPES_CSANIMKEY_H

/*
 * One key of a clCSModel animation track (game/csAnim.cpp), 0x2C bytes. The
 * result-screen parts keep their tracks as const tables of these.
 *   CSANIM_LABEL  a goto target named by count
 *   CSANIM_WAIT   stay hidden for count frames
 *   CSANIM_TWEEN  move towards the next key over count frames
 *   CSANIM_GOTO   jump to the label numbered count
 *   CSANIM_HOLD   show this key and stop
 *   CSANIM_END    end of the track (a goto must not reach it)
 */
#define CSANIM_LABEL 0
#define CSANIM_WAIT 1
#define CSANIM_TWEEN 2
#define CSANIM_GOTO 3
#define CSANIM_HOLD 4
#define CSANIM_END 5

typedef struct CSAnimKey {
    int type;
    int count;
    float x;
    float y;
    float scaleX;
    float scaleY;
    float rotation; /* radians */
    float r;
    float g;
    float b;
    float a;
} CSAnimKey;

#endif /* GAME_TYPES_CSANIMKEY_H */
