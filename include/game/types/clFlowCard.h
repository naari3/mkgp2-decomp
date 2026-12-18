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
struct CoinWait;
struct NameEntry;
struct clFlowCardCheck;
struct CardBuy;
struct CardEntry;

struct clFlowCard : clFlowProcess {
    int next;
    Own<SpritePair> sprites;
    CardRead *read;
    CoinWait *coin;
    NameEntry *name;
    clFlowCardCheck *print;
    int state;
    CardBuy *buy;
    CardEntry *entry;
    unsigned char newCard;
    unsigned char readOk;
    clFlowCard();
    ~clFlowCard();
    virtual int Update();
    virtual void Draw();
};

#endif
