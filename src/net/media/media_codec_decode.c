/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 pad0[8];
    s32 outFrame;
    s32 inFrame;
    u8 pad10[0x1C];
    s32 (*decode)(void *, u8 *, u8 *);
    s32 outFill;
    s32 inFill;
    void *state;
    u8 inBuf[0x1E0];
    u8 outBuf[0x800];
} Codec;
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memmove(u8 *, u8 *, s32);

/* Decode srcLen bytes of src through binding into dst, up to dstLen bytes, and keep what does
 * not fit or fill a frame for the next call. A binding without a frame size only copies. Return
 * the number of bytes put in dst. */
s32 media_codec_decode(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen) {
    Codec *codec = binding;
    s32 total = 0;
    s32 outFrame = codec->outFrame;
    s32 inFrame = codec->inFrame;
    s32 n;

    /* A zero frame size selects direct copying. */
    if (outFrame == 0) {
                while (srcLen > 0 || dstLen > 0) {
            if (dstLen <= 0) {
                n = 0x800 - codec->outFill;
                if (srcLen < n) {
                    n = srcLen;
                }
                if (n > 0) {
                    libc_memcpy(codec->outBuf + codec->outFill, src, n);
                    codec->outFill += n;
                }
                break;
            }
            if (codec->outFill > 0) {
                n = codec->outFill;
                if (dstLen < n) {
                    n = dstLen;
                }
                libc_memcpy(dst, codec->outBuf, n);
                codec->outFill -= n;
                dst += n;
                total += n;
                dstLen -= n;
                if (codec->outFill > 0) {
                    libc_memmove(codec->outBuf, codec->outBuf + n, codec->outFill);
                }
            } else {
                if (srcLen <= 0) {
                    return total;
                }
                n = dstLen < srcLen ? dstLen : srcLen;
                libc_memcpy(dst, src, n);
                dst += n;
                src += n;
                dstLen -= n;
                srcLen -= n;
                total += n;
            }
        }
        return total;
    }
    if (dstLen > 0 && codec->outFill > 0) {
        n = codec->outFill;
        if (dstLen < n) {
            n = dstLen;
        }
        libc_memcpy(dst, codec->outBuf, n);
        dst += n;
        dstLen -= n;
        codec->outFill -= n;
        total += n;
        if (codec->outFill > 0) {
            libc_memmove(codec->outBuf, codec->outBuf + total, codec->outFill);
        }
    }
    while (codec->inFill >= inFrame) {
        if (dstLen >= outFrame) {
            codec->decode(codec->state, codec->inBuf, dst);
            dst += outFrame;
            dstLen -= outFrame;
            total += outFrame;
            codec->inFill -= inFrame;
            if (codec->inFill > 0) {
                libc_memmove(codec->inBuf, codec->inBuf + inFrame, codec->inFill);
            }
        } else {
            if (codec->outFill + outFrame > 0x800) {
                break;
            }
            codec->decode(codec->state, codec->inBuf, codec->outBuf + codec->outFill);
            codec->outFill += outFrame;
            codec->inFill -= inFrame;
            if (codec->inFill > 0) {
                libc_memmove(codec->inBuf, codec->inBuf + inFrame, codec->inFill);
            }
        }
    }
    while (srcLen > 0) {
        if (dstLen >= outFrame) {
            srcLen -= inFrame;
            codec->decode(codec->state, src, dst);
            dst += outFrame;
            dstLen -= outFrame;
            src += inFrame;
            total += outFrame;
        } else {
            if (codec->outFill + outFrame <= 0x800) {
                srcLen -= inFrame;
                codec->decode(codec->state, src, codec->outBuf + codec->outFill);
                src += inFrame;
                codec->outFill += outFrame;
            } else {
                if (codec->inFill + inFrame > 0x1E0) {
                    break;
                }
                if (srcLen < inFrame) {
                    break;
                }
                srcLen -= inFrame;
                libc_memcpy(codec->inBuf + codec->inFill, src, inFrame);
                src += inFrame;
                codec->inFill += inFrame;
            }
        }
    }
    return total;
}
