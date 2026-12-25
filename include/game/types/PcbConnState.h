#ifndef GAME_TYPES_PCBCONNSTATE_H
#define GAME_TYPES_PCBCONNSTATE_H

/* State of a cabinet link socket: TCPConn::state (PcbConn.cpp) and
 * TCPListenState::state (PcbListener.cpp). Named after the debug names in
 * g_pcbConnStateNames (TCPConn.c); 11 has no name there. */
enum PcbConnState {
    PCBCONN_CUTTING = 0,      /* the peer closed it, or receives kept failing */
    PCBCONN_CLOSE = 1,        /* close the socket, then wait and reopen */
    PCBCONN_OPEN = 2,
    PCBCONN_BIND = 3,
    PCBCONN_LISTEN = 4,
    PCBCONN_ACCEPT = 5,
    PCBCONN_ACTIVE = 6,       /* linked */
    PCBCONN_CONNECT = 7,
    PCBCONN_CONNECT_WAIT = 8, /* "C->WAIT": listener closes, then WAIT */
    PCBCONN_WAIT = 9,         /* countdown before the next OPEN */
    PCBCONN_OVER = 10,        /* gave up after 16 closes */
    PCBCONN_DISABLED = 11     /* PcbConn_MarkDisabled */
};

#endif
