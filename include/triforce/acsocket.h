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

/* acGetLastError's codes besides the AcMediaCmdResult values, named after
 * the BSD errno each message in NamCam.cpp's AcError_LogIfError describes. */
enum AcSocketError {
    AC_EINTR = 4,         /* interrupted before the data was received */
    AC_EBADF = 9,         /* invalid descriptor */
    AC_EWOULDBLOCK = 11,  /* a send on a non-blocking socket would block */
    AC_EACCES = 13,       /* broadcast address on a socket without broadcast */
    AC_EFAULT = 14,       /* name points outside the process's memory */
    AC_ENFILE = 23,       /* system file table full */
    AC_EMFILE = 24,       /* process descriptor table full */
    AC_EMSGSIZE = 36,     /* message too large to send unsplit */
    AC_EAFNOSUPPORT = 47, /* address not usable with this socket */
    AC_EADDRINUSE = 48,   /* address already in use */
    AC_EADDRNOTAVAIL = 49, /* address not allowed */
    AC_ENOTSOCK = 50,     /* descriptor is not a socket */
    AC_ENETUNREACH = 51,  /* network unreachable */
    AC_ENOBUFS = 55,      /* out of buffers */
    AC_EISCONN = 56,      /* socket already connected */
    AC_ENOTCONN = 57,     /* connection-type socket not connected */
    AC_ETIMEDOUT = 60,    /* timed out */
    AC_ECONNREFUSED = 61, /* connection refused */
    AC_EHOSTUNREACH = 65, /* remote host unreachable */
    AC_EHOSTDOWN = 67,    /* remote host down */
    AC_EINPROGRESS = 68,  /* non-blocking connect not finished */
    AC_EALREADY = 69      /* previous non-blocking connect still running */
};

/* The socket address acBind / acConnect / acAccept take (16 bytes, laid
 * out as BSD's sockaddr_in). */
typedef struct AcSockAddrIn {
    unsigned char len;
    unsigned char family;  /* AC_AF_INET */
    unsigned short port;
    unsigned int addr;
    unsigned char zero[8];
} AcSockAddrIn;

enum { AC_AF_INET = 2 };
enum { AC_SOCK_STREAM = 1 }; /* the socket type every caller asks for */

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
