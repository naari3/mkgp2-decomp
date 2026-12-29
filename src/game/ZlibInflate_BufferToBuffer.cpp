/* Inflate a zlib stream (after an 8-byte header) from src into dst, staging
 * input and output through two static 0x6000-byte buffers. */
#include "zlib.h"
#include "game/types/mem_fns.h"

extern unsigned char g_zlibInBuf[0x6000];  /* input staging buffer */
extern unsigned char g_zlibOutBuf[0x6000];  /* output staging buffer */

extern "C" void *ZlibInflate_BufferToBuffer(const void *src, void *dst, int srcLen)
{
    int remain;
    z_stream strm;

    strm.zalloc = 0;
    strm.zfree = 0;
    strm.opaque = 0;
    strm.next_in = 0;
    strm.avail_in = 0;
    if (inflateInit(&strm) != Z_OK) {
        return 0;
    }
    strm.next_out = g_zlibOutBuf;
    strm.avail_out = 0x6000;
    unsigned char *out = (unsigned char *)dst;
    remain = srcLen - 8;
    const unsigned char *input = (const unsigned char *)src + 8;
    int err = 0;
    while (err != Z_STREAM_END) {
        if (strm.avail_in == 0) {
            strm.next_in = g_zlibInBuf;
            /* err holds the size of the next input chunk here. */
            err = 0x6000;
            if (remain < 0x6000) {
                err = remain;
            }
            memset(g_zlibInBuf, 0, 0x6000);
            memcpy(g_zlibInBuf, input, err);
            strm.avail_in = err;
            remain -= err;
            input += err;
        }
        err = inflate(&strm, Z_NO_FLUSH);
        if (err == Z_STREAM_END) {
            break;
        }
        if (err != Z_OK) {
            return 0;
        }
        if (strm.avail_out == 0) {
            memcpy(out, g_zlibOutBuf, 0x6000);
            strm.next_out = g_zlibOutBuf;
            strm.avail_out = 0x6000;
            out += 0x6000;
        }
    }
    err = 0x6000 - strm.avail_out;
    if (err != 0) {
        memcpy(out, g_zlibOutBuf, err);
    }
    if (inflateEnd(&strm) != Z_OK) {
        return 0;
    }
    return dst;
}

unsigned char g_zlibInBuf[0x6000];
unsigned char g_zlibOutBuf[0x6000];
