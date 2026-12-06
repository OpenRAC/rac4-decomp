/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F0A78). */
typedef struct {
    s32 val;
    s32 width;
    s8 sep;
} Type2;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} Type3;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} Type5;

typedef struct {
    Type2 f[10];
} Type6;

extern Type6 D_004AFBE8;
extern u8 D_00191F01[];

extern void *func_L00_00517808(void);
extern Type3 *func_L00_00538190(void);
extern s32 func_L00_0052D030(u8 *, u32, Type2 *, s32);
extern s32 func_L00_00538508(Type3 *, unsigned long);
extern unsigned long func_L00_00539038(Type3 *, unsigned long);
extern Type3 *func_L00_00538390(Type3 *);
extern s32 func_L00_00539310(Type3 *, unsigned long);
extern s32 func_L00_00539488(Type3 *, unsigned long);
extern unsigned long func_L00_005390E0(Type3 *, unsigned long);
extern s32 func_L00_005377B0(Type3 *, Type3 *, Type3 *);
extern s32 func_L00_00537BB0(Type3 *, Type3 *, Type3 *);
extern s32 func_L00_005391C0(Type3 *, unsigned long);
extern void func_L00_00538180(Type3 *);
extern Type3 *func_L00_005383D0(Type3 *, Type3 *);
extern s32 func_L00_005388A8(Type3 *, s32);
extern s32 func_L00_00537F68(Type3 *);
extern s32 func_L00_005386D0(Type3 *, u8 *);
extern void func_L00_00538038(Type3 *);
extern s32 func_L00_0052D298(Type5 *, Type5 *, long);

s32 func_L00_0052C878(Type5 *out, s32 type, u8 *data, u32 len) {
    s32 ret;
    s32 frac;
    s32 tzh;
    s32 tzm;
    s32 tzs;
    Type4 *ctx;
    u32 *t;

    frac = 0;
    ctx = func_L00_00517808();
    ret = 0;
    tzh = 0;
    tzm = 0;
    tzs = 0;

    if (data == 0 || out == 0) {
        ret = 0x2721;
        goto end;
    }
    t = &out->hi;
    if (type == 1 || type == 2 || type == 6) {
        s32 notleap = 0;
        Type6 fa = D_004AFBE8;
        Type3 *bn;
        Type3 *bn2;
        Type3 tmp;
        u8 buf[8];
        s32 n;
        s32 year, month, day, hour, min, sec;
        s32 c;
        s32 leap;

        bn = func_L00_00538190();
        if (bn == 0) {
            ret = 0x2715;
            goto end;
        }
        if (type == 2) {
            fa.f[0].width = 4;
            fa.f[6].width = 1;
        } else if (type == 6) {
            fa.f[0].width = 4;
            fa.f[1].sep = fa.f[2].sep = fa.f[3].sep = fa.f[4].sep = fa.f[5].sep = ':';
        }
        n = func_L00_0052D030(data, len, fa.f, 10);
        year = fa.f[0].val;
        month = fa.f[1].val;
        day = fa.f[2].val;
        hour = fa.f[3].val;
        min = fa.f[4].val;
        sec = fa.f[5].val;
        c = fa.f[6].sep;
        if (type == 1) {
            if (n < 5) {
                ret = 0x2726;
                goto end;
            }
            if (year < 50) {
                year += 100;
            }
            year += 1900;
            if (n == 5) {
                sec = 0;
                c = fa.f[5].sep;
            } else if (n == 7) {
                tzs = fa.f[5].sep;
                tzh = sec;
                tzm = fa.f[6].val;
            } else if (n == 8) {
                tzh = fa.f[6].val;
                tzs = c;
                tzm = fa.f[7].val;
            }
            func_L00_00538508(bn, year);
        } else if (type == 6) {
            if (n != 6) {
                ret = 0x2724;
                goto end;
            }
            c = 'Z';
            func_L00_00538508(bn, year);
        } else {
            if (n < 7) {
                ret = 0x2724;
                goto end;
            }
            frac = fa.f[6].val;
            c = fa.f[7].sep;
            if (n == 9) {
                tzh = fa.f[7].val;
                tzs = c;
                tzm = fa.f[8].val;
            }
            func_L00_00538508(bn, year);
        }
        leap = 0;
        if (func_L00_00539038(bn, 400) == 0 || (func_L00_00539038(bn, 4) == 0 && func_L00_00539038(bn, 100) != 0)) {
            leap = 1;
        } else {
            notleap = bn->neg == 0;
        }
        if (month > 12) {
            ret = 0x2726;
            goto end;
        }
        if (ctx->days[leap][month] < ctx->days[leap][month - 1] + day) {
            ret = 0x2726;
            goto end;
        }
        if (hour > 23 || min > 59 || sec > 60 || tzh > 12 || tzm > 59) {
            ret = 0x2726;
            goto end;
        }
        if (tzs != '+' && tzs != '-') {
            s32 u = (D_00191F01[c] & 2) ? c - 0x20 : c;
            if (u != 'Z') {
                ret = 0x2726;
                goto end;
            }
        }
        if (sec == 60) {
            sec = 59;
        }
        bn2 = func_L00_00538390(bn);
        if (bn2 == 0) {
            ret = 0x2715;
            goto end;
        }
        func_L00_00539310(bn, 1970);
        if (bn->neg == 0) {
            func_L00_00539310(bn2, 1);
        }
        func_L00_00539488(bn, 365);
        func_L00_005390E0(bn2, 4);
        func_L00_005377B0(bn, bn, bn2);
        func_L00_005390E0(bn2, 25);
        func_L00_00537BB0(bn, bn, bn2);
        func_L00_005390E0(bn2, 4);
        func_L00_005377B0(bn, bn, bn2);
        func_L00_00539310(bn, 477);
        if (notleap && bn->neg != 0) {
            func_L00_005391C0(bn, 1);
        }
        func_L00_005391C0(bn, ctx->days[leap][month - 1]);
        func_L00_005391C0(bn, day - 1);
        func_L00_00539488(bn, 24);
        func_L00_005391C0(bn, hour);
        func_L00_00539488(bn, 60);
        func_L00_005391C0(bn, min);
        func_L00_00539488(bn, 60);
        func_L00_005391C0(bn, sec);
        func_L00_00538180(&tmp);
        func_L00_005383D0(&tmp, bn);
        func_L00_005388A8(&tmp, 0x40);
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
        buf[4] = buf[5] = buf[6] = buf[7] = 0;
        func_L00_005386D0(&tmp, &buf[8 - (func_L00_00537F68(&tmp) + 7) / 8]);
        func_L00_00538038(&tmp);
        t[1] = (unsigned long)buf[7] | ((unsigned long)buf[6] << 8) | ((unsigned long)buf[5] << 16) | ((unsigned long)buf[4] << 24);
        t[0] = (unsigned long)buf[3] | ((unsigned long)buf[2] << 8) | ((unsigned long)buf[1] << 16) | ((unsigned long)buf[0] << 24);
        if (bn->neg != 0) {
            t[0] = ~t[0];
            t[1] = ~t[1] + 1;
            if (t[1] == 0) {
                t[0]++;
            }
        }
        t[2] = frac * 100000000;
        func_L00_00538038(bn);
        func_L00_00538038(bn2);
        {
            s32 off = (tzh * 60 + tzm) * 60;
            if (tzs == '+') {
                off = -off;
            }
            func_L00_0052D298(out, out, off * 1000);
        }
    } else if (type == 3) {
        u8 *p;
        u8 *q;
        u32 i;

        if (len > 8) {
            ret = 0x2726;
            goto end;
        }
        t[2] = 0;
        t[1] = 0;
        t[0] = 0;
        p = data + len - 1;
        q = (u8 *)&t[1];
        *q++ = *p--;
        i = 0;
        if (p >= data) {
            do {
                if (++i >= 4) {
                    break;
                }
                *q++ = *p--;
            } while (p >= data);
        }
        if (p >= data) {
            q = (u8 *)&t[0];
            *q++ = *p--;
            i = 0;
            if (p >= data) {
                do {
                    if (++i >= 4) {
                        break;
                    }
                    *q++ = *p--;
                } while (p >= data);
            }
        }
    } else {
        ret = 0x2724;
        goto end;
    }
end:
    return ret;
}
