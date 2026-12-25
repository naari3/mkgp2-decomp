#ifndef TRIFORCE_ACSOCKET_H
#define TRIFORCE_ACSOCKET_H

/* The media board socket API of src/triforce/acsocket.c, with the
 * types the game's callers use (int; the definitions say s32 / u32, and
 * NamCam's switch on acGetLastError comes out different with long). A call starts a
 * request; acPollResponse / acReadResponse fetch its result. Data moves
 * through the board's buffers at byte offsets (`off`), copied in and out
 * with AcSock_WriteTxBuf / AcSock_ReadRxBuf. */

/* Media board command results (the names Backup.cpp's acModifyMyIPaddr
 * report prints). */
enum AcMediaCmdResult {
    AC_MEDIACMD_OK = 0,
    AC_MEDIACMD_ERR = -1,
    AC_MEDIACMD_ERR_CANNOT_OPEN = -2,   /* not sent, bad argument or link condition */
    AC_MEDIACMD_ERR_NOT_SUPPORTED = -3, /* counted as success */
    AC_MEDIACMD_ERR_ARG = -4,
    AC_MEDIACMD_ERR_RES_TIMEOUT = -6
};

#ifdef __cplusplus
extern "C" {
#endif

int acSocket(int domain, int type, int proto);
int acSetTimeOuts(int s, int sendTimeout, int recvTimeout, int connectTimeout);
int acSend(int s, unsigned int off, int len, int flags);
int acSelect(int nfds, void *rd, void *wr, void *ex, void *tv);
int acRecv(int s, unsigned int off, int len, int flags);
int acModifyMyIPaddr(const char *ip, int mask);
int acListen(int s, int backlog);
int acInetAddr(const char *str);
int acGetLastError(int s);
int acConnect(int s, const void *addr, int len);
int acClosesocket(int s);
int acBind(int s, const void *addr, int len);
int acAccept(int s, void *addr, unsigned int *len);
int acPollResponse(int s);
int acReadResponse(int s);

int AcSock_CloseAll(void);
unsigned int AcSock_InetAddr(const char *str);
int AcSock_WriteTxBuf(unsigned char *src, unsigned int off, int len);
int AcSock_WriteTxChunk(unsigned char *src, unsigned int off, int len, int tx, int rx);
int AcSock_ReadRxBuf(unsigned int off, unsigned char *dst, int len);
int AcSock_ReadRxChunk(unsigned int off, unsigned char *dst, int len, int tx, int rx);
int AcSock_Init(unsigned int *cfg);

#ifdef __cplusplus
}
#endif

#endif /* TRIFORCE_ACSOCKET_H */
