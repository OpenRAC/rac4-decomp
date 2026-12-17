/* cflags: -fno-opt-stack */
/* PAL reconstruction of newlib's __sfvwrite from the retained draft.
 * See the Berkeley stdio notices in THIRD_PARTY_NOTICES.md. */
#include "common.h"


typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *bfbase;
    s32 bfsize;
    s32 lbfsize;
    s32 cookie;
    s32 (*read)();
    s32 (*write)(s32, u8 *, s32);
} FILE_;

typedef struct {
    u8 *base;
    u32 len;
} Iov;

typedef struct {
    Iov *iov;
    s32 iovcnt;
    s32 resid;
} Uio;

extern void *func_0011A41C(void *, void *, s32);
extern u8 *func_0011A1F0(u8 *, s32, s32);
extern s32 func_0011C2D8__pal(void *);
extern s32 func_0011E9A8(FILE_ *);

s32 func_0011D020(FILE_ *fp, Uio *uio)
{
    u32 len;
    u8 *p;
    Iov *iov;
    s32 w;
    s32 s;
    u8 *nl;
    s32 nldist;

    if ((len = uio->resid) == 0) {
        return 0;
    }
    if (((fp->flags & 8) == 0 || fp->bfbase == 0) && func_0011E9A8(fp)) {
        return -1;
    }
    iov = uio->iov;
    len = 0;
    /* Unbuffered output goes directly to the write callback. */
    if (fp->flags & 2) {
        do {
            while (len == 0) {
                p = iov->base;
                len = iov->len;
                iov++;
            }
            w = fp->write(fp->cookie, p, len < 0x401 ? len : 0x400);
            if (w <= 0) {
                goto err;
            }
            p += w;
            len -= w;
        } while ((uio->resid -= w) != 0);
    } else {
        s32 nlknown = 0;

        if ((fp->flags & 1) == 0) {
            do {
                while (len == 0) {
                    p = iov->base;
                    len = iov->len;
                    iov++;
                }
                w = fp->w;
                if (fp->flags & 0x200) {
                    if (len < w) {
                        w = len;
                    }
                    func_0011A41C(fp->p, p, w);
                    fp->w -= w;
                    fp->p += w;
                    w = len;
                } else if (fp->p > fp->bfbase && len > w) {
                    func_0011A41C(fp->p, p, w);
                    fp->p += w;
                    if (func_0011C2D8__pal(fp)) {
                        goto err;
                    }
                } else if (len >= (w = fp->bfsize)) {
                    w = fp->write(fp->cookie, p, w);
                    if (w <= 0) {
                        goto err;
                    }
                } else {
                    w = len;
                    func_0011A41C(fp->p, p, w);
                    fp->w -= w;
                    fp->p += w;
                }
                p += w;
                len -= w;
            } while ((uio->resid -= w) != 0);
        } else {
            do {
                while (len == 0) {
                    p = iov->base;
                    len = iov->len;
                    iov++;
                    nlknown = 0;
                }
                /* Keep the distance to the next newline across short writes. */
                if (!nlknown) {
                    nl = func_0011A1F0(p, '\n', len);
                    nldist = nl ? nl + 1 - p : len + 1;
                    nlknown = 1;
                }
                s = len < nldist ? len : nldist;
                w = fp->w + fp->bfsize;
                if (fp->p > fp->bfbase && s > w) {
                    func_0011A41C(fp->p, p, w);
                    fp->p += w;
                    if (func_0011C2D8__pal(fp)) {
                        goto err;
                    }
                } else if (s >= (w = fp->bfsize)) {
                    w = fp->write(fp->cookie, p, w);
                    if (w <= 0) {
                        goto err;
                    }
                } else {
                    w = s;
                    func_0011A41C(fp->p, p, w);
                    fp->w -= w;
                    fp->p += w;
                }
                if ((nldist -= w) == 0) {
                    if (func_0011C2D8__pal(fp)) {
                        goto err;
                    }
                    nlknown = 0;
                }
                p += w;
                len -= w;
            } while ((uio->resid -= w) != 0);
        }
    }
    return 0;

err:
    fp->flags |= 0x40;
    return -1;
}
