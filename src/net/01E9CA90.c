/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
#include "common.h"

#include "net_transfer.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Msg_0C;
typedef struct { u8 b[4]; } Addr;
typedef struct { s8 b[2]; } Pair;

typedef struct {
    char _p0[0x30];
    Addr f30;
    Pair f34;
} Type3;

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x18];
    u8 *first;
    u8 *second;
    s32 f20;
    s32 f24;
    char _p28[0x4];
    Type2 *f2C;
};

typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x14];
    s32 f28;
    s32 f2C;
    char _p30[0x4];
    Type2 *f34;
    Type2 *f38;
} Type1;

typedef struct {
    char _p0[0x4];
    Addr f4;
    char _p8[0x8];
} Type4;

extern u8 *D_00167EF4;
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9B700(u8 *, u8 *, u8 *);

/* Copies the current entry's payload and sender into the caller's buffers and releases it, then sends request 0xF once when the list is empty. */
s32 func_01E9CA90(s32 a, s32 b, Type1 *p, u8 *buf, s32 size, s32 *out_len, Type4 *out, Pair *out2)
{
    Msg_0C m;
    NetTransferList l;
    Type2 *e;
    s32 ret;
    s32 n;

    ret = 0;
    *out_len = 0;
    *(s32 *)out2 = 0;
    func_0011A518(out, 0, 0x10);
    if (p->f28 != 0) {
        e = p->f34;
    } else {
        e = p->f38;
    }
    if (e != NULL && size > 0) {
        func_0011A518(out, 0, 0x10);
        out->f4 = ((Type3 *)e->first)->f30;
        *out2 = ((Type3 *)e->first)->f34;
        n = e->f20 - 0x36;
        if (size < n) {
            n = size;
        }
        func_0011A370(buf, e->first + 0x36, n);
        buf += n;
        size -= n;
        ret = n;
        if (e->second != NULL && e->f24 > 0 && size > 0) {
            n = e->f24;
            if (size < n) {
                n = size;
            }
            func_0011A370(buf, e->second, n);
            ret += n;
        }
        if (p->f28 != 0) {
            func_0011A518(p->f34, 0, 0x30);
        } else {
            func_01E9B700(D_00167EF4, e->first, e->second);
            p->f38 = p->f38->f2C;
        }
    }
    if (p->f28 != 0) {
        e = p->f34;
        if (p->f2C == 0 && e->first == NULL && e->f20 == 0) {
            m.f0 = 0xF;
            m.f4 = p->f10;
            m.f8 = size;
            l.count = 0;
            l.total = 0;
            n = func_01E9D828(&m, sizeof(m), &l);
            ret = n;
            if (n == 0) {
                p->f2C = 1;
            }
        }
    }
    return ret;
}
