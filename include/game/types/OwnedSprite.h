#ifndef GAME_TYPES_OWNEDSPRITE_H
#define GAME_TYPES_OWNEDSPRITE_H

#include <memory>
#include "game/sprite/Sprite.h"

/* A sprite a screen owns and deletes with itself. */
#if defined(__MWERKS__) || __cplusplus < 201103L
typedef std::auto_ptr<Sprite> OwnedSprite;
#else
typedef std::unique_ptr<Sprite> OwnedSprite;
#endif

#endif /* GAME_TYPES_OWNEDSPRITE_H */
