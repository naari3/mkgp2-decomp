/* Inflate a zlib stream (after an 8-byte header) from src into dst, staging
 * input and output through two static 0x6000-byte buffers. */
#include "zlib.h"
#include "game/types/mem_fns.h"

#define ZLIB_STAGE_SIZE 0x6000

extern unsigned char g_zlibInBuf[ZLIB_STAGE_SIZE];  /* input staging buffer */
extern unsigned char g_zlibOutBuf[ZLIB_STAGE_SIZE]; /* output staging buffer */

void *ZlibInflate_BufferToBuffer(const void *src, void *dst, int srcLen)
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
    strm.avail_out = ZLIB_STAGE_SIZE;
    unsigned char *out = (unsigned char *)dst;
    remain = srcLen - 8;
    const unsigned char *input = (const unsigned char *)src + 8;
    int err = 0;
    while (err != Z_STREAM_END) {
        if (strm.avail_in == 0) {
            strm.next_in = g_zlibInBuf;
            /* err holds the size of the next input chunk here. */
            err = ZLIB_STAGE_SIZE;
            if (remain < ZLIB_STAGE_SIZE) {
                err = remain;
            }
            memset(g_zlibInBuf, 0, ZLIB_STAGE_SIZE);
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
            memcpy(out, g_zlibOutBuf, ZLIB_STAGE_SIZE);
            strm.next_out = g_zlibOutBuf;
            strm.avail_out = ZLIB_STAGE_SIZE;
            out += ZLIB_STAGE_SIZE;
        }
    }
    err = ZLIB_STAGE_SIZE - strm.avail_out;
    if (err != 0) {
        memcpy(out, g_zlibOutBuf, err);
    }
    if (inflateEnd(&strm) != Z_OK) {
        return 0;
    }
    return dst;
}

unsigned char g_zlibInBuf[ZLIB_STAGE_SIZE];
unsigned char g_zlibOutBuf[ZLIB_STAGE_SIZE];
