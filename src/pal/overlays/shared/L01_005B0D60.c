#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    u32 f0;
    u32 f4;
    char pad8[4];
    s32 fC;
    char pad10[0x22];
    u8 f32;
    u8 f33;
    char pad34[1];
    u8 f35;
    char pad36[0xCE];
    f32 f104;
};

extern s32 func_004765F0(void *);
extern s32 func_00476660(void *);
extern s32 func_00481A48(void *object, s32 mode, s32 temporary);

/* Stores arg1 in byte 0x32 of the object's entry when it is higher and the flag tests pass, calling func_00481A48 with byte 0x33 first if set; returns 1 then, else 0. */
s32 func_L01_005B0D60(void *arg0, s32 arg1) {
    Type1 *e;

    e = (Type1 *)func_004765F0(arg0);
    if (e == NULL) {
        return 0;
    }
    if (func_00476660(arg0) == 0) {
        return 0;
    }
    if ((e->f0 & 0x40) == 0) {
        return 0;
    }
    if (e->f4 & 0x80) {
        return 0;
    }
    if (e->f32 >= arg1) {
        return 0;
    }
    if (arg1 < 5 && e->f104 <= 0.0f) {
        return 0;
    }
    if (arg1 == 4 && (e->f4 & 0xE000) == 0) {
        return 0;
    }
    if (arg1 == 3 && (e->f4 & 0x6000) == 0) {
        return 0;
    }
    if (arg1 == 2 && (e->f4 & 0x2000) == 0) {
        return 0;
    }
    if (e->f33 != 0) {
        func_00481A48(arg0, e->f33, 1);
    }
    e->f32 = arg1;
    e->fC = 1;
    e->f35 = 0;
    return 1;
}
