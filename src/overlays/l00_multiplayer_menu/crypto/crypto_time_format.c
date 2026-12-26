/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F02A0). */
/* LOG
 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue;

typedef struct {
    s32 f0;
    s32 f4;
    TimeValue v;
} CryptoTime;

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

extern u8 utc_time_format[];
extern u8 generalized_time_format_string[];
extern u8 iso_time_format[];

extern void *crypto_lib_state_get(void);
extern BigNum *bn_new(void);
extern s32 BN_set_word(BigNum *, unsigned long);
extern unsigned long bn_mod_word(BigNum *, unsigned long);
extern BigNum *bn_dup(BigNum *);
extern s32 bn_sub_word(BigNum *, unsigned long);
extern s32 bn_mul_word(BigNum *, unsigned long);
extern unsigned long bn_div_word(BigNum *, unsigned long);
extern s32 BN_add(BigNum *, BigNum *, BigNum *);
extern s32 bn_sub(BigNum *, BigNum *, BigNum *);
extern s32 bn_add_word(BigNum *, unsigned long);
extern void bn_free(BigNum *);
extern s32 bn_lshift(BigNum *, BigNum *, s32);
extern unsigned long bn_get_word(BigNum *);
extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(u8 *, u8 *, ...);

/* Writes a time value as a UTC time string, a generalized time string, an ISO-style string or a
   big-endian integer, according to type. Returns 0 or an error code. */
s32 crypto_time_format(CryptoTime *time, s32 type, u8 *buffer, s32 *length_out, s32 buffer_length) {
    TimeGlobals *ctx;
    s32 ret;
    TimeValue *t;

    ctx = crypto_lib_state_get();
    ret = 0;

    if (buffer == 0 || time == 0) {
        ret = 0x2721;
        goto end;
    }
    t = &time->v;
    if (type == 1 || type == 2 || type == 6) {
        s32 day = -1;
        s32 year, yday, m, leap;

        s32 hour, min, sec;
        TimeValue tmp;
        BigNum *bn3;
        s32 neg = 0;
        BigNum *bn4;
        BigNum *bn;
        BigNum *bn2;
        bn = bn_new();
        if (bn == 0) {
            ret = 0x2715;
            goto end;
        }
        if (time->v.hi < 0) {
            tmp.hi = ~time->v.hi;
            tmp.lo = ~t->lo;
            tmp.ns = t->ns;
            t = &tmp;
            t->lo++;
            if (t->lo == 0) {
                t->hi++;
            }
            neg = 1;
        }
        BN_set_word(bn, t->hi);
        bn_lshift(bn, bn, 32);
        bn_add_word(bn, t->lo);
        if (neg) {
            bn->neg = 1;
        }
        sec = (s32)bn_div_word(bn, 60);
        min = (s32)bn_div_word(bn, 60);
        hour = (s32)bn_div_word(bn, 24);
        bn2 = bn_dup(bn);
        if (bn2 == 0) {
            ret = 0x2715;
            goto end;
        }
        bn_mul_word(bn2, 400);
        bn_div_word(bn2, 146097);
        bn3 = bn_dup(bn2);
        if (bn3 == 0) {
            ret = 0x2715;
            goto end;
        }
        bn_add_word(bn2, 1970);
        bn4 = bn_dup(bn2);
        if (bn4 == 0) {
            ret = 0x2715;
            goto end;
        }
        if (bn->neg == 0) {
            bn_sub_word(bn4, 1);
        }
        bn_mul_word(bn3, 365);
        bn_div_word(bn4, 4);
        BN_add(bn3, bn3, bn4);
        bn_div_word(bn4, 25);
        bn_sub(bn3, bn3, bn4);
        bn_div_word(bn4, 4);
        BN_add(bn3, bn3, bn4);
        bn_sub_word(bn3, 477);
        if (bn->neg != 0 && bn2->neg == 0 &&
            !(bn_mod_word(bn2, 400) == 0 || (bn_mod_word(bn2, 4) == 0 && bn_mod_word(bn2, 100) != 0))) {
            bn_add_word(bn3, 1);
        }
        bn_sub(bn, bn, bn3);
        if (bn->neg != 0) {
            bn_sub_word(bn2, 1);
            bn_add_word(bn, (bn_mod_word(bn2, 400) == 0 || (bn_mod_word(bn2, 4) == 0 && bn_mod_word(bn2, 100) != 0)) ? 366 : 365);
        }
        leap = 0;
        yday = (s32)bn_get_word(bn);
        if (bn_mod_word(bn2, 400) == 0 || (bn_mod_word(bn2, 4) == 0 && bn_mod_word(bn2, 100) != 0)) {
            if (yday < 366) {
                leap = 1;
            } else {
                bn_add_word(bn2, 1);
                yday -= 366;
            }
        } else if (yday >= 365) {
            bn_add_word(bn2, 1);
            yday -= 365;
            if (bn_mod_word(bn2, 400) == 0 || (bn_mod_word(bn2, 4) == 0 && bn_mod_word(bn2, 100) != 0)) {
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
            year = (s32)bn_get_word(bn2);
            if (bn2->neg != 0 || year > 0x801 || year < 0x79E) {
                ret = 0x2723;
                goto end;
            }
            *length_out = 14;
            if (buffer_length < 14) {
                ret = 0x2720;
                goto end;
            }
            libc_sprintf(buffer, utc_time_format, year % 100, m, day, hour, min, sec);
        } else if (type == 2) {
            year = (s32)bn_get_word(bn2);
            if (bn2->neg != 0 || year > 9999) {
                ret = 0x2723;
                goto end;
            }
            *length_out = 17;
            if (buffer_length < 17) {
                ret = 0x2720;
                goto end;
            }
            libc_sprintf(buffer, generalized_time_format_string, year, m, day, hour, min, sec, t->ns / 100000000);
        } else if (type == 6) {
            year = (s32)bn_get_word(bn2);
            if (bn2->neg != 0 || year > 9999) {
                ret = 0x2723;
                goto end;
            }
            *length_out = 20;
            if (buffer_length < 20) {
                ret = 0x2720;
                goto end;
            }
            libc_sprintf(buffer, iso_time_format, year, m, day, hour, min, sec);
        }
        bn_free(bn);
        bn_free(bn2);
        bn_free(bn3);
        bn_free(bn4);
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
        if (buffer_length < n) {
            *length_out = n;
            ret = 0x2720;
            goto end;
        }
        libc_memset(buffer, fill, buffer_length - n);
        *length_out = buffer_length;
        p = buffer + buffer_length - 1;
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
