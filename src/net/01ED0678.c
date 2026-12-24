/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA42D8(s32);
extern void *func_01ED2458();
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9FFD8(void *arg0, s32 arg1);
extern s32 func_01EA0EB8(s32, void *, void *, void *);
extern u16 *func_01ED0BE0();
extern s32 func_01EAB270(void *);
typedef struct {
    u8 pad[0x14];
    s32 (*f14)(s32, void *);
    s32 (*f18)(s32, void *);
    u8 pad1C[0x54];
    s32 (*f70)(s32, u8, void *);
} Ops;

extern s32 D_00167F3C[];

typedef struct {
    void *p;
    s32 len;
} Ent;

typedef struct {
    Ent e[8];
    s32 total;
    s32 cnt;
} Iov;

#define IOV_PUSH(l, ptr, n) \
    if ((l).cnt < 8) { \
        (l).e[(l).cnt].p = ptr; \
        (l).e[(l).cnt].len = n; \
        (l).total += n; \
        (l).cnt++; \
    }

/* Answers a request for the next part of the entry's id list, or for the peer's part number if it differs, through func_01EA0EB8. */
s32 func_01ED0678(void *arg0) {
    struct { u16 seq; u8 part; u8 pad; s32 id; } hdr;
    u8 flag[2];
    s32 req[12];
    Iov iov;
    u16 other;
    u32 want;
    u32 i;
    s32 ret;
    s32 err;
    s32 ok;
    u32 n;
    u16 *ids;
    u8 *e;

    e = func_01ED2458(arg0);
    if (e == NULL) {
        return 0x1E;
    }
    err = func_01EA42D8(((Ops *)D_00167F3C[0])->f14(*(s32 *)((u8 *)arg0 + 0x474), &hdr));
    if (err != 0) {
        return err;
    }
    hdr.part = e[0x78];
    hdr.id = *(s32 *)((u8 *)arg0 + 0x404);
    err = func_01EA42D8(((Ops *)D_00167F3C[0])->f18(*(s32 *)((u8 *)arg0 + 0x474), &other));
    if (err != 0) {
        return err;
    }
    err = func_01EA42D8(((Ops *)D_00167F3C[0])->f70(*(s32 *)((u8 *)arg0 + 0x474), e[0x78], &want));
    if (err != 0) {
        return err;
    }
    if (hdr.seq == other) {
        ids = func_01ED0BE0(arg0, hdr.part);
        if (ids == NULL) {
            return 0;
        }
        n = *(u32 *)(e + 0x14);
        ok = n + 1 == want;
        if (!ok) {
            for (i = 0; i < n; i++) {
                if (ids[i] == 0xFFFE) {
                    ok = 1;
                    break;
                }
            }
        }
        if (ok) {
            *(s32 *)(e + 0x7C) = 1;
            func_01EAB270(e + 0x80);
            flag[1] = 0x1F;
            iov.cnt = 0;
            iov.total = 0;
            flag[0] = 0;
            IOV_PUSH(iov, &hdr, 8);
            IOV_PUSH(iov, flag, 2);
            func_0011A518(req, 0, 0x30);
            req[1] = 0x100;
            req[11] = *(s32 *)e;
            for (i = 0; i < *(u32 *)e; i++) {
                if (((u16 *)*(u8 **)(e + 0x8C))[i] != 0xFFFE) {
                    func_01E9FFD8(&req[2], ((u16 *)*(u8 **)(e + 0x8C))[i]);
                }
            }
            ret = func_01EA0EB8(0x50, arg0, req, iov.e);
            if (ret != 0) {
                return ret;
            }
        }
    } else {
        flag[1] = 0x1E;
        iov.cnt = 0;
        iov.total = 0;
        flag[0] = 0;
        IOV_PUSH(iov, &hdr, 8);
        IOV_PUSH(iov, flag, 2);
        func_0011A518(req, 0, 0x30);
        req[1] = other;
        req[11] = *(s32 *)e;
        ret = func_01EA0EB8(0x10, arg0, req, iov.e);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
