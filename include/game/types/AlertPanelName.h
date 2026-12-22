#ifndef GAME_TYPES_ALERTPANELNAME_H
#define GAME_TYPES_ALERTPANELNAME_H

/* A player name of the kart alert panel: six 16-bit characters, copied as
 * three words (KartAlertPanel.cpp). Not clFlowCard's NameBuf. */
typedef struct AlertPanelName AlertPanelName;
struct AlertPanelName {
    /* 0x000 */ int w[3];
};

#endif /* GAME_TYPES_ALERTPANELNAME_H */
