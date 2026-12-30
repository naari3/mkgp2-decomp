#ifndef GAME_TYPES_CLCSPARTSCHALLENGE_H
#define GAME_TYPES_CLCSPARTSCHALLENGE_H

/* clCSPartsChallenge (game/clCSPartsChallenge.cpp): the cup trophy part of the result
 * screens, with the cup title and caption. 0x44 bytes. */
#include "game/types/clCSPartsInerface.h"

struct clMnPedalSprTask;

/* clCSPartsChallenge::state, in the order Update steps through them. */
enum ChallengeStep {
    CHALLENGE_TITLE_IN = 0,     /* the banner and letter fade in (15 frames) */
    CHALLENGE_TITLE_WAIT = 1,   /* the pedal prompt, up to 300 frames */
    CHALLENGE_TO_BLACK = 2,     /* the screen goes black (15) */
    CHALLENGE_BLACK = 3,        /* black (30); then the card is set up */
    CHALLENGE_FROM_BLACK = 4,   /* the black clears (15) */
    CHALLENGE_CARD_IN = 5,      /* the card fades in (15) */
    CHALLENGE_CARD_WAIT = 6,    /* the pedal prompt, up to 600 frames */
    CHALLENGE_DONE = 7          /* the music fades out; finished is set */
};

class clCSPartsChallenge : public clCSPartsInerface {
public:
    int cup;
    int state;
    float stateTimer; /* frames in the current state */
    float loopTimer;  /* counts 0 to 120 again and again; nothing reads it */
    clMnPedalSprTask *pedal;
    struct SpriteAnimHandle *anims[3];
    int sprite;
    unsigned char done;
    float letterTimer; /* the invitation letter's glow, a 90-frame cycle */

    clCSPartsChallenge();
    virtual ~clCSPartsChallenge();
    void NextState();
    virtual void Update();
    void StartCardBurst();
    virtual void Draw();
    virtual void Render();
    bool HasPedal() const { return pedal ? true : false; }
    void OpenPedal();
    void DrawCaption(float fade);
    void DrawTitle(float fade); /* fade: 0 transparent .. 1 opaque */
};

#endif /* GAME_TYPES_CLCSPARTSCHALLENGE_H */
