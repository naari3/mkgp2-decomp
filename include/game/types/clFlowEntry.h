#ifndef GAME_TYPES_CLFLOWENTRY_H
#define GAME_TYPES_CLFLOWENTRY_H

#include "game/types/clFlowProcess.h"

struct ChoicePanel;
struct Sprite;

/* The entry step of the game flow: the countdown in which linked cabinets
 * join (clFlowEntry.cpp). */
class clFlowEntry : public clFlowProcess {
public:
    virtual ~clFlowEntry();
    virtual int Update();
    virtual void Draw();
    int Poll();
    clFlowEntry();
    unsigned char done;     /* the wait is over: every cabinet joined or the time ran out */
    unsigned char cardMode; /* the choice panel is open */
    unsigned char cardDone; /* a choice was made (or forced before the end); the panel closes */
    unsigned char takeCard; /* the card reader is usable: take in a card */
    int peers;              /* cabinets that joined, for the sprite */
    float timeLeft;
    int next;
    Sprite *sprite, *fade;
    ChoicePanel *choice; /* opened by the cancel button; its option 0 leaves to race alone */
};

#endif
