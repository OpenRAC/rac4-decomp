/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA42D8(s32);
extern void *func_01ED2458();
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9FFD8(void *arg0, s32 arg1);
extern void func_01EA0EB8(s32, void *, void *, void *);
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

// Builds a two-part request from the entry's header and id list and passes it to func_01EA0EB8.
s32 func_01ED0018(void *arg0) {
    u8 hdr[8];
    u8 flag[2];
    s32 req[12];
    Iov iov;
    Ent *b;
    s32 *l;
    s32 t;
    s32 off;
    u32 i;
    s32 ret;
    u8 *e;

    e = func_01ED2458();
    if (e == NULL) {
        return 0x17;
    }
    ret = func_01EA42D8(((s32 (*)(s32, void *))*(s32 *)((u8 *)D_00167F3C[0] + 0x14))(*(s32 *)((u8 *)arg0 + 0x474), hdr));
    if (ret != 0) {
        return ret;
    }
    *(s32 *)(hdr + 4) = *(s32 *)((u8 *)arg0 + 0x404);
    hdr[2] = e[0x78];
    if (e[0x78] == 0xFF) {
        return ret;
    }
    if (*(s32 *)(e + 0x7C) == 0) {
        return ret;
    }
    flag[1] = 0x20;
    b = iov.e;
    l = &b[0].len;
    iov.cnt = 0;
    iov.total = 0;
    flag[0] = 0;
    *l = 8;
    b[0].p = hdr;
    t = iov.cnt + 1;
    iov.total += 8;
    iov.cnt = t;
    if (t < 8) {
        off = t * 8;
        *(s32 *)((u8 *)l + off) = 2;
        *(void **)((u8 *)b + off) = flag;
        iov.total += 2;
        iov.cnt += 1;
    }
    func_0011A518(req, 0, 0x30);
    req[1] = 0x100;
    req[11] = *(s32 *)e;
    for (i = 0; i < *(u32 *)e; i++) {
        if (((u16 *)*(u8 **)(e + 0x8C))[i] != 0xFFFE) {
            func_01E9FFD8(&req[2], ((u16 *)*(u8 **)(e + 0x8C))[i]);
        }
    }
    func_01EA0EB8(0x50, arg0, req, b);
    *(s32 *)(e + 0x7C) = 0;
    return 0;
}
