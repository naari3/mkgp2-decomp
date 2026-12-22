#ifndef GAME_TYPES_DELETABLE_H
#define GAME_TYPES_DELETABLE_H

/* An owned object the scene deletes through its virtual dtor; clCGameMR
 * also calls the next two slots (a begin/end pair) on it. */
struct Deletable {
    virtual ~Deletable();
    virtual unsigned char Begin();
    virtual void End();
};

#endif /* GAME_TYPES_DELETABLE_H */
