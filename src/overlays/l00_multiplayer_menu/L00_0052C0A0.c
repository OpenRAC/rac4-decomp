/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F02A0). */
/* LOG
 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    Type2 v;
} Type3;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} Type4;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} Type5;

extern u8 D_004AFB78[];
extern u8 D_004AFB98[];
extern u8 D_004AFBC0[];

extern void *func_L00_00517808(void);
extern Type4 *func_L00_00538190(void);
extern s32 func_L00_00538508(Type4 *, unsigned long);
extern unsigned long func_L00_00539038(Type4 *, unsigned long);
extern Type4 *func_L00_00538390(Type4 *);
extern s32 func_L00_00539310(Type4 *, unsigned long);
extern s32 func_L00_00539488(Type4 *, unsigned long);
extern unsigned long func_L00_005390E0(Type4 *, unsigned long);
extern s32 func_L00_005377B0(Type4 *, Type4 *, Type4 *);
extern s32 func_L00_00537BB0(Type4 *, Type4 *, Type4 *);
extern s32 func_L00_005391C0(Type4 *, unsigned long);
extern void func_L00_00538038(Type4 *);
extern s32 func_L00_00538938(Type4 *, Type4 *, s32);
extern unsigned long func_L00_00538478(Type4 *);
extern void func_0011A518(void *, s32, s32);
extern s32 func_0011D920(u8 *, u8 *, ...);

s32 func_L00_0052C0A0(Type3 *out, s32 type, u8 *buf, s32 *plen, s32 buflen) {
    Type5 *ctx;
    s32 ret;
    Type2 *t;

    ctx = func_L00_00517808();
    ret = 0;

    if (buf == 0 || out == 0) {
        ret = 0x2721;
        goto end;
    }
    t = &out->v;
    if (type == 1 || type == 2 || type == 6) {
        s32 day = -1;
        s32 year, yday, m, leap;

        s32 hour, min, sec;
        Type2 tmp;
        Type4 *bn3;
        s32 neg = 0;
        Type4 *bn4;
        Type4 *bn;
        Type4 *bn2;
        bn = func_L00_00538190();
        if (bn == 0) {
            ret = 0x2715;
            goto end;
        }
        if (out->v.hi < 0) {
            tmp.hi = ~out->v.hi;
            tmp.lo = ~t->lo;
            tmp.ns = t->ns;
            t = &tmp;
            t->lo++;
            if (t->lo == 0) {
                t->hi++;
            }
            neg = 1;
        }
        func_L00_00538508(bn, t->hi);
        func_L00_00538938(bn, bn, 32);
        func_L00_005391C0(bn, t->lo);
        if (neg) {
            bn->neg = 1;
        }
        sec = (s32)func_L00_005390E0(bn, 60);
        min = (s32)func_L00_005390E0(bn, 60);
        hour = (s32)func_L00_005390E0(bn, 24);
        bn2 = func_L00_00538390(bn);
        if (bn2 == 0) {
            ret = 0x2715;
            goto end;
        }
        func_L00_00539488(bn2, 400);
        func_L00_005390E0(bn2, 146097);
        bn3 = func_L00_00538390(bn2);
        if (bn3 == 0) {
            ret = 0x2715;
            goto end;
        }
        func_L00_005391C0(bn2, 1970);
        bn4 = func_L00_00538390(bn2);
        if (bn4 == 0) {
            ret = 0x2715;
            goto end;
        }
        if (bn->neg == 0) {
            func_L00_00539310(bn4, 1);
        }
        func_L00_00539488(bn3, 365);
        func_L00_005390E0(bn4, 4);
        func_L00_005377B0(bn3, bn3, bn4);
        func_L00_005390E0(bn4, 25);
        func_L00_00537BB0(bn3, bn3, bn4);
        func_L00_005390E0(bn4, 4);
        func_L00_005377B0(bn3, bn3, bn4);
        func_L00_00539310(bn3, 477);
        if (bn->neg != 0 && bn2->neg == 0 &&
            !(func_L00_00539038(bn2, 400) == 0 || (func_L00_00539038(bn2, 4) == 0 && func_L00_00539038(bn2, 100) != 0))) {
            func_L00_005391C0(bn3, 1);
        }
        func_L00_00537BB0(bn, bn, bn3);
        if (bn->neg != 0) {
            func_L00_00539310(bn2, 1);
            func_L00_005391C0(bn, (func_L00_00539038(bn2, 400) == 0 || (func_L00_00539038(bn2, 4) == 0 && func_L00_00539038(bn2, 100) != 0)) ? 366 : 365);
        }
        leap = 0;
        yday = (s32)func_L00_00538478(bn);
        if (func_L00_00539038(bn2, 400) == 0 || (func_L00_00539038(bn2, 4) == 0 && func_L00_00539038(bn2, 100) != 0)) {
            if (yday < 366) {
                leap = 1;
            } else {
                func_L00_005391C0(bn2, 1);
                yday -= 366;
            }
        } else if (yday >= 365) {
            func_L00_005391C0(bn2, 1);
            yday -= 365;
            if (func_L00_00539038(bn2, 400) == 0 || (func_L00_00539038(bn2, 4) == 0 && func_L00_00539038(bn2, 100) != 0)) {
                leap = 1;
            }
        }
        for (m = 1; m < 13; m++) {
            if (yday < ctx->days[leap][m]) {
                day = yday - ctx->days[leap][m - 1];
                break;
            }
        }
        day++;
        if (type == 1) {
            year = (s32)func_L00_00538478(bn2);
            if (bn2->neg != 0 || year > 0x801 || year < 0x79E) {
                ret = 0x2723;
                goto end;
            }
            *plen = 14;
            if (buflen < 14) {
                ret = 0x2720;
                goto end;
            }
            func_0011D920(buf, D_004AFB78, year % 100, m, day, hour, min, sec);
        } else if (type == 2) {
            year = (s32)func_L00_00538478(bn2);
            if (bn2->neg != 0 || year > 9999) {
                ret = 0x2723;
                goto end;
            }
            *plen = 17;
            if (buflen < 17) {
                ret = 0x2720;
                goto end;
            }
            func_0011D920(buf, D_004AFB98, year, m, day, hour, min, sec, t->ns / 100000000);
        } else if (type == 6) {
            year = (s32)func_L00_00538478(bn2);
            if (bn2->neg != 0 || year > 9999) {
                ret = 0x2723;
                goto end;
            }
            *plen = 20;
            if (buflen < 20) {
                ret = 0x2720;
                goto end;
            }
            func_0011D920(buf, D_004AFBC0, year, m, day, hour, min, sec);
        }
        func_L00_00538038(bn);
        func_L00_00538038(bn2);
        func_L00_00538038(bn3);
        func_L00_00538038(bn4);
    } else if (type == 3) {
        s32 n = 8;
        s32 fill = 0;
        s32 sign = 1;
        s32 found = 0;
        u32 i;
        s32 v;
        u8 *p;
        u8 *q;

        if (t->hi < 0) {
            sign = -1;
            fill = -1;
        }
        v = sign * t->hi;
        for (i = 3; (s32)i >= 0; i--) {
            if (((v >> (i * 8)) & 0xFF) != 0) {
                found = 1;
                break;
            }
            n--;
        }
        if (!found) {
            v = sign * t->lo;
            for (i = 3; (s32)i >= 0; i--) {
                if (((v >> (i * 8)) & 0xFF) != 0) {
                    break;
                }
                n--;
            }
        }
        if (buflen < n) {
            *plen = n;
            ret = 0x2720;
            goto end;
        }
        func_0011A518(buf, fill, buflen - n);
        *plen = buflen;
        p = buf + buflen - 1;
        q = (u8 *)&t->lo;
        i = 0;
        *p-- = *q++;
        if (n != 0) {
            do {
                if (++i >= 4) {
                    break;
                }
                *p-- = *q++;
            } while (i != n);
            if (i != n) {
                q = (u8 *)&t->hi;
                *p-- = *q++;
                i = 0;
                if (n != 4) {
                    do {
                        if (++i >= 4) {
                            break;
                        }
                        *p-- = *q++;
                    } while (i + 4 != n);
                }
            }
        }
    } else {
        goto err;
    }
    goto end;
    do {
err:
        ret = 0x2724;
    } while (0);
end:
    return ret;
}
