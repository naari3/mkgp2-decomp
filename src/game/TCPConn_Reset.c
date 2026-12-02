/* TCPConn_Reset @ 0x80087170 (size 0x68)
 *
 * Marks a TCP connection as resetting and seeds the retry/timeout counter
 * based on whether the global game timer has expired.
 *
 * state: 10 = closed/terminal, 1 = resetting. portCycle: 0xF while the
 * timer still runs, 0 once it has expired (TCPConnCloseInit's name).
 *
 * Returns 1 on successful reset, 0 when the connection is already terminal.
 */

typedef struct TCPConnResetView {
    int socket;
    int retry;
    int mode;
    int state;
    unsigned char pad10[0x28];
    int portCycle;
} TCPConnResetView;

extern unsigned int IsGlobalTimerExpired(void);

#pragma exceptions on
int TCPConn_Reset(TCPConnResetView *conn) {
    int ret;
    unsigned char timerExpired;

    if (conn->state == 10) {
        ret = 0;
    } else {
        conn->state = 1;
        timerExpired = (unsigned char)IsGlobalTimerExpired();
        if (timerExpired) {
            conn->portCycle = 0;
        } else {
            conn->portCycle = 0xF;
        }
        ret = 1;
    }
    return ret;
}
#pragma exceptions reset
