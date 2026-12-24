#ifndef GAME_TYPES_SPRITEHOLDER_H
#define GAME_TYPES_SPRITEHOLDER_H

struct SpriteHolder {
    void *s;
    struct Sprite *get() const { return (struct Sprite *)s; } /* auto_ptr's get */
    SpriteHolder(void *p) : s(p) {}
    ~SpriteHolder() throw();
};

#endif /* GAME_TYPES_SPRITEHOLDER_H */
