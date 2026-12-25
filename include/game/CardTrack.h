#ifndef GAME_CARDTRACK_H
#define GAME_CARDTRACK_H

/* The magnetic card's data track: card_pack writes the player record into
 * this many bytes, and the reader sends and returns that many. */
enum CardTrackSize {
    CARD_TRACK_BYTES = 0x45
};

#endif /* GAME_CARDTRACK_H */
