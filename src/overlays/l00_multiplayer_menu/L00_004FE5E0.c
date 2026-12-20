/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C27E0 (src/levels/39_multiplayer_menu/L39_004C2588.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

/* ssl3_ctrl (OpenSSL 0.9.x s3_lib.c), as DNAS trimmed it */
typedef struct {
    s64 flags;
    u8 pad8[0x118 - 0x8];
    s32 total_renegotiations;
    s32 num_renegotiations;
} S3_004C27E0;
typedef struct {
    u8 pad0[0x54];
    S3_004C27E0 *s3;
    u8 pad58[0x88 - 0x58];
    void *certs;
} S_004C27E0;

extern void *func_L00_00508028(void *);
extern s32 func_L00_005081E0(void *, void *);
extern void func_004F7AC0(void *);
extern void func_L00_004F79A0(void *);
extern void func_L00_00508310(void *, void (*)(void *));

s32 func_L00_004FE5E0(S_004C27E0 *s, s32 cmd, s32 larg, void *parg) {
    s32 ret = 0;

    switch (cmd) {
    case 7:
        break;
    case 8:
        ret = s->s3->num_renegotiations;
        break;
    case 9:
        ret = s->s3->num_renegotiations;
        s->s3->num_renegotiations = 0;
        break;
    case 10:
        ret = s->s3->total_renegotiations;
        break;
    case 11:
        ret = (s32)s->s3->flags;
        break;
    case 17:
        if (s->certs == 0 && (s->certs = func_L00_00508028(0)) == 0) {
            return 0;
        }
        if (func_L00_005081E0(s->certs, parg) > 0) {
            func_004F7AC0(parg);
            ret = 1;
        }
        break;
    case 18:
        if (s->certs != 0) {
            func_L00_00508310(s->certs, func_L00_004F79A0);
            s->certs = 0;
        }
        ret = 1;
        break;
    }
    return ret;
}
