/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0xC];
    u32 fC;
    u32 f10;
    u32 f14;
    char _p18[0x18];
    s32 f30;
    char _p34[0x312 - 0x34];
    u8 f312[0x414 - 0x312];
    u32 f414;
    char _p418[0x4];
    u8 *f41C;
};

extern void func_0011EAA0(char *, s32, char *);
extern void *func_0011A41C(u8 *, u8 *, s32);
extern void *func_0011A370(void *, const void *, s32);
extern void func_01EAE230(u8 *, u8 *, u32);
extern s32 func_01EDF348(Conn *, u8, u8 *, u32 *);
extern s32 func_01EE00A0(Conn *, u8 *, s32);
extern s32 func_01EE0D90__pal(Conn *, u8 *, s32);
extern s32 func_01EDFE90__pal(Conn *, u8 *, s32);
extern u32 func_01EE05B8(Conn *, s32, u32);
extern char D_00199F28[];
extern char D_0019A070[];
extern char D_0019A0C8[];
extern char D_0019A0E8[];
extern char D_0019A108[];

/* SSL record layer: buffer incoming bytes, parse 5-byte record headers (type, version 3.0, length), decrypt and check each record, then dispatch it by content type. */
s32 func_01EDFB28__pal(Conn *c, u8 *src, u32 len) {
    u32 used = 0;
    s32 total = 0;
    u32 n;
    u8 *p;
    u32 length;
    u8 type;
    u8 major;
    u8 minor;
    u32 rec;
    u32 plen;

    c->f30 = 0;
    while ((len != 0 || used != 0) && c->f30 == 0) {
        if (c->f10 != 0 && len != 0) {
            if (c->f14 != 0) {
                func_0011A41C(c->f41C, c->f41C + c->f10, c->f14);
            }
            c->f10 = 0;
        }
        n = c->f414 - c->f14 - c->f10;
        if (len < n) {
            n = len;
        }
        if (n != 0) {
            if (c->f414 < c->f10 + c->f14 + n) {
                c->f30 = -2;
                func_0011EAA0(D_00199F28, 0x287, D_0019A070);
                break;
            }
            func_0011A370(c->f41C + c->f10 + c->f14, src, n);
            len -= n;
            src += n;
            total += n;
            c->f14 += n;
        } else if (used == 0) {
            break;
        }
        p = c->f41C + c->f10;
        used = 0;
        if (c->f14 < 5) {
            continue;
        }
        type = *p++;
        major = *p++;
        minor = *p++;
        length = *p++;
        length <<= 8;
        length += *p++;
        if (major != 3 || minor != 0) {
            c->f30 = -2;
            if (major != 3) {
                func_0011EAA0(D_00199F28, 0x2B7, D_0019A0C8);
            }
            if (minor != 0) {
                func_0011EAA0(D_00199F28, 0x2B8, D_0019A0E8);
            }
            break;
        }
        rec = length + 5;
        if (c->f14 < rec) {
            continue;
        }
        plen = length;
        switch (c->fC) {
        case 0:
            break;
        case 3:
        case 4:
        case 5:
            func_01EAE230(c->f312, p, length);
            if (func_01EDF348(c, type, p, &plen) != 0) {
                c->f30 = -2;
            }
            break;
        default:
            c->f30 = -2;
            break;
        }
        if (c->f30 == 0) {
            switch (type) {
            case 20:
                func_01EE00A0(c, p, plen);
                break;
            case 21:
                func_01EE0D90__pal(c, p, plen);
                break;
            case 22:
                func_01EDFE90__pal(c, p, plen);
                break;
            case 23:
                func_01EE05B8(c, (s32)p, plen);
                break;
            default:
                func_0011EAA0(D_00199F28, 0x2F1, D_0019A108);
                break;
            }
        }
        used = rec;
        c->f10 += used;
        c->f14 -= used;
    }
    if (c->f14 >= c->f414) {
        c->f30 = -2;
        func_0011EAA0(D_00199F28, 0x301, D_0019A108);
    }
    return total;
}
