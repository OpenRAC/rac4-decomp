/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F0A78). */
typedef struct {
    s32 val;
    s32 width;
    s8 sep;
} TimeField;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} TimeGlobals;

typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} CryptoTime;

typedef struct {
    TimeField f[10];
} TimeFieldList;

extern TimeFieldList time_string_fields;
extern u8 libc_ctype_table[];

extern void *crypto_lib_state_get(void);
extern BigNum *bn_new(void);
extern s32 crypto_time_parse_fields(u8 *, u32, TimeField *, s32);
extern s32 BN_set_word(BigNum *, unsigned long);
extern unsigned long bn_mod_word(BigNum *, unsigned long);
extern BigNum *bn_dup(BigNum *);
extern s32 bn_sub_word(BigNum *, unsigned long);
extern s32 bn_mul_word(BigNum *, unsigned long);
extern unsigned long bn_div_word(BigNum *, unsigned long);
extern s32 BN_add(BigNum *, BigNum *, BigNum *);
extern s32 bn_sub(BigNum *, BigNum *, BigNum *);
extern s32 bn_add_word(BigNum *, unsigned long);
extern void bn_init(BigNum *);
extern BigNum *bn_copy(BigNum *, BigNum *);
extern s32 bn_mask_bits(BigNum *, s32);
extern s32 bn_num_bits(BigNum *);
extern s32 BN_bn2bin(BigNum *, u8 *);
extern void bn_free(BigNum *);
extern s32 crypto_time_add_ms(CryptoTime *, CryptoTime *, long);

/* Reads a time value from a UTC time, generalized time or ISO-style string, or from a big-endian
   integer, according to type. Returns 0 or an error code. */
s32 crypto_time_parse(CryptoTime *time, s32 type, u8 *data, u32 length) {
    s32 ret;
    s32 frac;
    s32 tzh;
    s32 tzm;
    s32 tzs;
    TimeGlobals *ctx;
    u32 *t;

    frac = 0;
    ctx = crypto_lib_state_get();
    ret = 0;
    tzh = 0;
    tzm = 0;
    tzs = 0;

    if (data == 0 || time == 0) {
        ret = 0x2721;
        goto end;
    }
    t = &time->hi;
    if (type == 1 || type == 2 || type == 6) {
        s32 notleap = 0;
        TimeFieldList fa = time_string_fields;
        BigNum *bn;
        BigNum *bn2;
        BigNum tmp;
        u8 buf[8];
        s32 n;
        s32 year, month, day, hour, min, sec;
        s32 c;
        s32 leap;

        bn = bn_new();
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
        n = crypto_time_parse_fields(data, length, fa.f, 10);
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
            BN_set_word(bn, year);
        } else if (type == 6) {
            if (n != 6) {
                ret = 0x2724;
                goto end;
            }
            c = 'Z';
            BN_set_word(bn, year);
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
            BN_set_word(bn, year);
        }
        leap = 0;
        if (bn_mod_word(bn, 400) == 0 || (bn_mod_word(bn, 4) == 0 && bn_mod_word(bn, 100) != 0)) {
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
            s32 u = (libc_ctype_table[c] & 2) ? c - 0x20 : c;
            if (u != 'Z') {
                ret = 0x2726;
                goto end;
            }
        }
        if (sec == 60) {
            sec = 59;
        }
        bn2 = bn_dup(bn);
        if (bn2 == 0) {
            ret = 0x2715;
            goto end;
        }
        bn_sub_word(bn, 1970);
        if (bn->neg == 0) {
            bn_sub_word(bn2, 1);
        }
        bn_mul_word(bn, 365);
        bn_div_word(bn2, 4);
        BN_add(bn, bn, bn2);
        bn_div_word(bn2, 25);
        bn_sub(bn, bn, bn2);
        bn_div_word(bn2, 4);
        BN_add(bn, bn, bn2);
        bn_sub_word(bn, 477);
        if (notleap && bn->neg != 0) {
            bn_add_word(bn, 1);
        }
        bn_add_word(bn, ctx->days[leap][month - 1]);
        bn_add_word(bn, day - 1);
        bn_mul_word(bn, 24);
        bn_add_word(bn, hour);
        bn_mul_word(bn, 60);
        bn_add_word(bn, min);
        bn_mul_word(bn, 60);
        bn_add_word(bn, sec);
        bn_init(&tmp);
        bn_copy(&tmp, bn);
        bn_mask_bits(&tmp, 0x40);
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
        buf[4] = buf[5] = buf[6] = buf[7] = 0;
        BN_bn2bin(&tmp, &buf[8 - (bn_num_bits(&tmp) + 7) / 8]);
        bn_free(&tmp);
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
        bn_free(bn);
        bn_free(bn2);
        {
            s32 off = (tzh * 60 + tzm) * 60;
            if (tzs == '+') {
                off = -off;
            }
            crypto_time_add_ms(time, time, off * 1000);
        }
    } else if (type == 3) {
        u8 *p;
        u8 *q;
        u32 i;

        if (length > 8) {
            ret = 0x2726;
            goto end;
        }
        t[2] = 0;
        t[1] = 0;
        t[0] = 0;
        p = data + length - 1;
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
