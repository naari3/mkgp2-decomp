#ifndef GAME_TYPES_CLFLOWCARD_H
#define GAME_TYPES_CLFLOWCARD_H

#include "game/types/clFlowProcess.h"

/* Owning pointer; the destructor (delete p) is defined where it is used. */
template <class T> struct Own {
    T *p;
    Own(T *q) throw() : p(q) {}
    ~Own() throw();
    T *operator->() const throw() { return p; }
};

struct SpritePair;
struct CardRead;
struct NewCardBuy;
struct NameEntry;
struct clFlowCardCheck;
struct CardRenew;
struct OldCardRewrite;

/* The card step of the game flow (clFlowCard.cpp). */
struct clFlowCard : clFlowProcess {
    /* Steps of the card flow: read the card, then buy a new card (NewCardBuy),
     * take a name, renew a used-up card (CardRenew) or rewrite a GP 1 card
     * (OldCardRewrite) and show the card check pages (clFlowCardCheck);
     * DONE goes on to FLOW_CLASS. */
    enum State {
        STATE_READ = 0,
        STATE_NEW_CARD = 1,
        STATE_NAME = 2,
        STATE_CHECK = 3,
        STATE_RENEW = 4,
        STATE_OLD_CARD = 5,
        STATE_DONE = 6
    };
    int next;
    Own<SpritePair> sprites;
    CardRead *read;
    NewCardBuy *newCard;
    NameEntry *name;
    clFlowCardCheck *check;
    int state;
    CardRenew *renew;
    OldCardRewrite *oldCard;
    unsigned char usedUp;     /* the card read has no plays left: offer a new card */
    unsigned char legacyCard; /* a GP 1 card (version 0/1): ask whether to rewrite it */
    clFlowCard();
    ~clFlowCard();
    virtual int Update();
    virtual void Draw();
};

#endif
