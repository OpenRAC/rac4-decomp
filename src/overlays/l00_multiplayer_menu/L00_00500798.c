/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4998). */
/* OpenSSL SSL_get_error (ssl_lib.c) */
typedef struct {
    char _p0[0x104];
    s32 f104;
} Type2;
typedef struct {
    s32 f0;
    char _p4[0x2C - 0x4];
    s32 f2C;
    char _p30[0x54 - 0x30];
    Type2 *f54;
} Type3;

extern unsigned long func_L00_00519F20(void);
extern s32 func_L00_00500CF0(void *);
extern s32 func_L00_005285B8(void *);
extern s32 func_L00_005285C0(void *);
extern s32 func_L00_004F7250(void *);
extern s32 func_L00_004F7260(void *);
extern s32 func_L00_004F7270(void *);
extern s32 func_L00_00516E38(void *);

s32 func_L00_00500798(Type3 *s, s32 i) {
    s32 reason;
    unsigned long l;
    void *bio;

    if (i > 0) {
        return 0;
    }
    l = func_L00_00519F20();
    if (l != 0) {
        if ((s32)((l >> 24) & 0xFF) == 2) {
            return 5;
        } else {
            return 1;
        }
    }
    if (i < 0 && func_L00_00500CF0(s) == 3) {
        bio = (void *)func_L00_005285B8(s);
        if (func_L00_004F7250(bio)) {
            return 2;
        } else if (func_L00_004F7260(bio)) {
            return 3;
        } else if (func_L00_004F7270(bio)) {
            reason = func_L00_00516E38(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (i < 0 && func_L00_00500CF0(s) == 2) {
        bio = (void *)func_L00_005285C0(s);
        if (func_L00_004F7260(bio)) {
            return 3;
        } else if (func_L00_004F7250(bio)) {
            return 2;
        } else if (func_L00_004F7270(bio)) {
            reason = func_L00_00516E38(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (i < 0 && func_L00_00500CF0(s) == 4) {
        return 4;
    }
    if (i == 0) {
        if (s->f0 == 2) {
            return 6;
        } else {
            if ((s->f2C & 2) && s->f54->f104 == 0) {
                return 6;
            }
        }
    }
    return 5;
}
