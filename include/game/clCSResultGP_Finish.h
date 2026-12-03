#ifndef GAME_CLCSRESULTGP_FINISH_H
#define GAME_CLCSRESULTGP_FINISH_H

/* Defined here, not in the .cpp: built with -sym on (non-deferred), the
 * function is generated first and goes to this header's .text section,
 * after the .cpp's functions, as in the target. */
void clCSResultGP::Finish() {
    delete this;
}

#endif
