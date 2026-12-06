/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9678). */
typedef struct Type2 Type2;

typedef struct Type3 {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} Type3;

typedef struct Type4 {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 f94;
    u8 pad98[0xB4 - 0x98];
    Type3 rrec;
    u8 padC4[0x100 - 0xC4];
    s32 f100;
    s32 f104;
    s32 f108;
    u8 pad10C[0x114 - 0x10C];
    s32 f114;
    s32 f118;
    u8 pad11C[0x120 - 0x11C];
    s32 f120;
} Type4;

typedef struct Type5 {
    u8 pad0[0xAC];
    s32 fAC;
} Type5;

typedef struct Type6 Type6;
typedef void (*Cb3_004C9678)(Type6 *, s32, s32);
typedef void (*Cb4_004C9678)(Type6 *, s32, s32, s32);

typedef struct Type7 {
    u8 pad0[0x7C];
    Cb3_004C9678 f7C;
    Cb4_004C9678 f80;
    s32 f84;
    Cb3_004C9678 f88;
    s32 f8C;
} Type7;

struct Type6 {
    s32 f0;
    u8 pad4[0x18 - 4];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Type6 *);
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[0x54 - 0x3C];
    Type4 *f54;
    u8 pad58[0x70 - 0x58];
    s32 f70;
    u8 pad74[0xB0 - 0x74];
    Type5 *fB0;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 fC0;
    Cb4_004C9678 fC4;
    s32 fC8;
    Cb3_004C9678 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    Type7 *fDC;
};

extern s32 func_L00_004FDFE0(void *);
extern s32 func_L00_00504C30(void *);
extern void func_L00_004FEF98(void *);
extern s32 func_L00_004FEFD8(void *);
extern s32 func_L00_00505C08(void *);
extern void func_L00_00507818(void *, void *);
extern void *func_L00_005285B8(void *);
extern void func_L00_004F7228(void *);
extern void func_L00_004F7200(void *);
extern void func_L00_0051A148(s32, ...);
extern s32 func_0011D920(u8 *, u8 *, ...);
extern void *func_0011A370(void *, const void *, unsigned int);
extern u8 D_004ACBC0[];
extern u8 D_004ACBC8[];
extern s32 func_L00_00505D50(void *, s32, s32);

s32 func_L00_00505478(Type6 *s, s32 type, s32 buf, s32 len)
{
    Type3 *rr;
    u8 tmp[16];
    Cb3_004C9678 cbh = 0;
    Cb3_004C9678 cb = 0;
    Cb4_004C9678 cb4 = 0;
    s32 cb4arg = 0;
    s32 cbarg = 0;
    s32 al;
    s32 i;
    s32 j;
    s32 ret;
    u32 n;

    if (s->f54->f94 == 0) {
        if (func_L00_004FDFE0(s) == 0) {
            return -1;
        }
    }
    if (s->f1C == 0 && (func_L00_00500CE0((Type2 *)s) & 0x3000)) {
        if (s->f20 == 0) {
            func_L00_004F84C8(0x14, 0x95, 0x44D, 0, 0);
            goto err;
        }
        i = s->f20(s);
        if (i < 0) {
            return i;
        }
        if (i == 0) {
            func_L00_004F84C8(0x14, 0x95, 0xE5, 0, 0);
            goto err;
        }
    }
start:
    s->f18 = 1;
    rr = &s->f54->rrec;
    if (rr->length == 0 || s->f38 == 0xF1) {
        ret = func_L00_00504C30(s);
        if (ret <= 0) {
            return ret;
        }
    }
    if ((s->f54->f100 != 0 && rr->type != 0x16) ||
        ((s->f54->flags & 0x800000) && rr->type != 0x14)) {
        func_L00_004F84C8(0x14, 0x95, 0x91, 0, 0);
        goto err;
    }
    if (s->f2C & 2) {
        rr->length = 0;
        s->f18 = 1;
        return 0;
    }
    if (rr->type == 0x16 && rr->length == 4 && rr->data[0] == 0 && s->fB0 != 0 && s->fB0->fAC != 0) {
        if (rr->data[1] != 0 || rr->data[2] != 0 || rr->data[3] != 0) {
            func_L00_004F84C8(0x14, 0x95, 0x69, 0, 0);
            goto err;
        }
        if (s->fC0 != 0) {
            cbh = s->fC0;
        } else if (s->fDC->f7C != 0) {
            cbh = s->fDC->f7C;
        }
        if (cbh != 0) {
            s32 save = s->f30;
            s->f30 = 0x1101;
            cbh(s, 0x1001, 1);
            s->f30 = save;
        }
        if (func_L00_00500CE0((Type2 *)s) == 3 && !(s->f54->flags & 1) && s->f54->f114 == 0) {
            func_L00_004FEF98(s);
            if (func_L00_004FEFD8(s) != 0) {
                j = s->f20(s);
                if (j < 0) {
                    return j;
                }
                if (j == 0) {
                    func_L00_004F84C8(0x14, 0x95, 0xE5, 0, 0);
                    goto err;
                }
            }
        }
        rr->length = 0;
        goto start;
    }
    if (rr->type != type || (s->f2C & 1)) {
        if (rr->type == 0x15) {
            al = 0x32;
            if (rr->length != 2 || rr->off != 0) {
                func_L00_004F84C8(0x14, 0x95, 0x65, 0, 0);
                goto f_err;
            }
            i = rr->data[0];
            j = rr->data[1];
            rr->length = 0;
            if (s->fC0 != 0) {
                cb = s->fC0;
            } else if (s->fDC->f7C != 0) {
                cb = s->fDC->f7C;
            }
            if (s->fC4 != 0) {
                cb4 = s->fC4;
                cb4arg = s->fC8;
            } else if (s->fDC->f80 != 0) {
                cb4arg = s->fDC->f84;
                cb4 = s->fDC->f80;
            }
            if (cb != 0) {
                cb(s, 0x4004, (i << 8) | j);
            }
            if (cb4 != 0) {
                cb4(s, 0x4004, (i << 8) | j, cb4arg);
            }
            if (i == 1) {
                s->f54->f104 = j;
                if (j == 0) {
                    s->f2C |= 2;
                    return 0;
                }
                rr->length = 0;
                goto start;
            }
            if (i == 2) {
                s->f18 = 1;
                s->f54->f108 = j;
                func_L00_004F84C8(0x14, 0x95, j + 0x3E8, 0, 0);
                func_0011D920(tmp, D_004ACBC0, j);
                func_L00_0051A148(2, D_004ACBC8, tmp);
                s->f2C |= 2;
                func_L00_00507818(s->fDC, s->fB0);
                return 0;
            }
            al = 0x2F;
            func_L00_004F84C8(0x14, 0x95, 0xF6, 0, 0);
            goto f_err;
        }
        if (s->f2C & 1) {
            s->f18 = 1;
            rr->length = 0;
            return 0;
        }
        if (rr->type == 0x14) {
            if (rr->length != 1 || rr->off != 0 || rr->data[0] != 1) {
                func_L00_004F84C8(0x14, 0x95, 0x67, 0, 0);
                goto err;
            }
            rr->length = 0;
            s->f54->f100 = 1;
            if (func_L00_00505C08(s) == 0) {
                goto err;
            }
            goto start;
        }
        if (rr->type == 0x16 && s->f1C == 0) {
            if ((s->f30 & 0xFFF) == 3 && !(s->f54->flags & 1)) {
                if (s->f54->flags & 0x10) {
                    s->f30 = 0x11D0;
                    s->f54->flags &= ~0x10;
                } else {
                    s->f30 = 0x2000;
                    s->f28 = 1;
                }
            }
            j = s->f20(s);
            if (j < 0) {
                return j;
            }
            if (j == 0) {
                func_L00_004F84C8(0x14, 0x95, 0xE5, 0, 0);
                return -1;
            }
            s->f18 = 3;
            {
                void *bio = func_L00_005285B8(s);
                func_L00_004F7228(bio);
                func_L00_004F7200(bio);
            }
            return -1;
        }
        switch (rr->type) {
        default:
            if (s->f0 == 0x301) {
                goto start;
            }
        case 0x14:
        case 0x15:
        case 0x16:
            al = 0xA;
            func_L00_004F84C8(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        case 0x17:
            if (s->f54->f120 != 0 && s->f54->f118 != 0 &&
                (((s->f30 & 0x1000) && s->f30 >= 0x1110 && s->f30 < 0x1121) ||
                 ((s->f30 & 0x2000) && s->f30 < 0x2121 && s->f30 >= 0x2110))) {
                s->f54->f120 = 0;
                return -1;
            }
            al = 0xA;
            func_L00_004F84C8(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        }
    } else {
        if ((func_L00_00500CE0((Type2 *)s) & 0x3000) && type == 0x17 && s->f70 == 0) {
            al = 0xA;
            func_L00_004F84C8(0x14, 0x95, 0x64, 0, 0);
            goto f_err;
        }
        if (s->f1C == 0) {
            if (s->fCC != 0) {
                cb = s->fCC;
                cbarg = s->fD0;
            } else if (s->fDC->f88 != 0) {
                cbarg = s->fDC->f8C;
                cb = s->fDC->f88;
            }
            if (cb != 0) {
                cb(s, 4, cbarg);
            }
        }
        if (len <= 0) {
            return len;
        }
        n = len;
        if (rr->length < n) {
            n = rr->length;
        }
        func_0011A370((void *)buf, rr->data + rr->off, n);
        rr->length -= n;
        rr->off += n;
        if (rr->length == 0) {
            s->f38 = 0xF0;
            rr->off = 0;
        }
        if (type == 0x16) {
            func_L00_004FE1F8((Type2 *)s, buf, n);
        }
        return n;
    }
f_err:
    func_L00_00505D50(s, 2, al);
err:
    return -1;
}
