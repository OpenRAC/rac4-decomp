/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C24C8). */
extern void *func_L00_004FACD8(s32);
extern void func_0011A518(void *, s32, s32);
extern s32 func_L00_0051A740(void);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct Type2 Type2;
typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(Type2 *);
} Type3;
struct Type2 {
    u8 pad0[8];
    Type3 *vt;
    u8 padC[0x48];
    u8 *f54;
};

s32 func_L00_004FE2C8(Type2 *arg0) {
    u8 *p = func_L00_004FACD8(0x198);

    if (p == 0 || (func_0011A518(p, 0, 0x198), (*(s32 *)(p + 0xF8) = func_L00_0051A740()) == 0)) {
        func_L00_004F84C8(0x14, 0x93, 0x21, 0, 0);
        return 0;
    }
    do {
        if ((*(s32 *)(p + 0xFC) = func_L00_0051A740()) != 0) {
            arg0->f54 = p;
            arg0->vt->f8(arg0);
            return 1;
        }
        func_L00_004F84C8(0x14, 0x93, 0x21, 0, 0);
        return 0;
    } while (0);
}
