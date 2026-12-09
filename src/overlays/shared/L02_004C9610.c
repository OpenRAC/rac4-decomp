#include "common.h"

extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L00_00599928(s32, s32);
extern u8 D_22CE00[];

// Per-frame setup of the linked record: when its +0x266D byte is set, call func_L00_00599928 once and fill nine entries of the table at D_22CE00, each row found through the vtable call at +0x4C.
void func_L02_004C9610(u8 *obj) {
    u8 *p170 = *(u8 **)(*(u8 **)(obj + 0xAC) + 0x170);
    u8 *s0 = *(u8 **)(p170 + 0x2B8);

    func_L00_0066D220(9, 0, obj);
    if (s0 != 0 && *(u8 *)(s0 + 0x266D) != 0) {
        func_L00_00599928(0x12, *(s32 *)(s0 + 0x2F00));
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(f32 *)(e + 0x20) = 0.3f;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x28) = 0x18;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x2C) = 0;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(f32 *)(e + 0x30) = 0.1f;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x38) = 0x18;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x2C) = 0;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(f32 *)(e + 0x40) = 0.01f;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x48) = 0x18;
        }
        {
            s32 (*fn)(void *) = *(s32 (**)(void *))(*(u8 **)(s0 + 0x14) + 0x4C);
            u8 *e = D_22CE00 + fn(s0) * 0x470;
            *(s32 *)(e + 0x2C) = 0;
        }
    }
}
