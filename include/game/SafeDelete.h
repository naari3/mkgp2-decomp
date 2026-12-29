#ifndef GAME_SAFEDELETE_H
#define GAME_SAFEDELETE_H

/* Deletes an object that may not be there and forgets it. The step stands in
 * more than sixty files; as an inline template it changes the code in nine of
 * them and as a macro in none, so the original had it as a macro (or written
 * out). The name is ours. */
#define SAFE_DELETE(p)  \
    if (p) {            \
        delete p;       \
        p = 0;          \
    }

#endif /* GAME_SAFEDELETE_H */
