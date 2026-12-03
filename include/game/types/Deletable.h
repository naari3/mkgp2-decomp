#ifndef GAME_TYPES_DELETABLE_H
#define GAME_TYPES_DELETABLE_H

/* An owned object the scene only ever deletes through its virtual dtor. */
struct Deletable {
    virtual ~Deletable();
};

#endif /* GAME_TYPES_DELETABLE_H */
