/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C36A8 */

typedef struct Type1 Type1;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl_clear_bad_session(void *);
extern void func_L00_00507938(void *);
extern void buf_mem_free(void *);
extern void ssl_clear_cipher_contexts(void *);
extern s32 func_L00_004FFA60(void *);
extern s32 ssl_switch_method(void *, Type1 *);

struct Type1 {
    s32 f00;
    char pad04[0x8 - 0x4];
    void (*f08)(void *);
};

typedef struct Type2 {
    Type1 *f00;
    char pad04[0xA4 - 0x4];
    s32 fA4;
} Type2;

typedef struct Type3 {
    s32 f00;
    s32 f04;
    Type1 *f08;
    char pad0C[0x18 - 0xC];
    s32 f18;
    char pad1C[0x20 - 0x1C];
    void *f20;
    s32 f24;
    char pad28[0x2C - 0x28];
    s32 f2C;
    s32 f30;
    char pad34[0x38 - 0x34];
    s32 f38;
    void *f3C;
    char pad40[0x58 - 0x40];
    s32 f58;
    s32 f5C;
    char pad60[0xB0 - 0x60];
    void *fB0;
    char padB4[0xD4 - 0xB4];
    s32 fD4;
    char padD8[0xDC - 0xD8];
    Type2 *fDC;
    char padE0[0x108 - 0xE0];
    s32 f108;
    s32 f10C;
} Type3;

/* Reset the connection state and preserve the current method when requested. */
s32 func_L00_004FF4A8(void *arg0, s32 keep) {
    Type3 *s = (Type3 *)arg0;

    if (s->f08 == 0) {
        ERR_put_error(0x14, 0xA5, 0xBC, 0, 0);
        return 0;
    }
    if (ssl_clear_bad_session(s)) {
        func_L00_00507938(s->fB0);
        s->fB0 = 0;
    }
    s->fD4 = 0;
    s->f5C = 0;
    s->f30 = s->f24 ? 0x6000 : 0x5000;
    s->f2C = 0;
    s->f04 = 0;
    s->f00 = s->f08->f00;
    s->f10C = s->f00;
    s->f18 = 1;
    s->f38 = 0xF0;
    s->f58 = s->fDC->fA4;
    if (s->f3C != 0) {
        buf_mem_free(s->f3C);
        s->f3C = 0;
    }
    ssl_clear_cipher_contexts(s);
    s->f108 = 0;
    if (!keep && (s->fB0 == 0 || s->f20 == (void *)func_L00_004FFA60)) {
        if (!ssl_switch_method(s, s->fDC->f00)) {
            return 0;
        }
    } else {
        s->f08->f08(s);
    }
    return 1;
}
