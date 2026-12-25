#include "common.h"

typedef struct {
    u8 p0[0x18];
    f32 f18;
} Type1;

typedef struct {
    u8 p0[0x20];
    Type1 *f20;
} Type2;

/* Returns arg2 unless the record linked at arg1+0x20 has a lower value at +0x18 than arg0, in
   which case 0. */
f32 func_L41_003BDF18(Type1 *arg0, Type2 *arg1, f32 arg2) {
    union {
        Type1 *p;
        u32 flag;
    } value;
    f32 left;
    f32 right;
    f32 result;

    value.p = arg1->f20;
    left = value.p->f18;
    right = arg0->f18;
    value.flag = 1;
    if (!(left < right)) {
        value.flag = 0;
    }
    result = 0.0f;
    if ((u8)value.flag == 0) {
        result = arg2;
    }
    return result;
}
