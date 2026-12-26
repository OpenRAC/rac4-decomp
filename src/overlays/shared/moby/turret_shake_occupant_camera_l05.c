#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern void func_L00_00599928(s32, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern u8 view_cameras_short[];

/* Seeds the timed entries of the table at `view_cameras_short` for the object's current slot, after a few vtable calls. */
void turret_shake_occupant_camera_l05(void *arg0) {
    u8 *st = *(u8 **)((u8 *)arg0 + 0xAC);
    u8 *s0 = *(u8 **)(*(u8 **)(st + 0x278) + 0x2B8);
    u8 *base;
    s32 idx;

    if (s0 != 0 && s0[0x266D] != 0) {
        func_L00_00599928(0x12, *(s32 *)(s0 + 0x2F00));
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        base = view_cameras_short;
        *(f32 *)(base + idx * 0x470 + 0x20) = 0.3f;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x28) = 0x18;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x2C) = 0;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(f32 *)(base + idx * 0x470 + 0x30) = 0.1f;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x38) = 0x18;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x2C) = 0;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(f32 *)(base + idx * 0x470 + 0x40) = 0.01f;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x48) = 0x18;
        idx = ((s32 (*)(void *))*(void **)(*(u8 **)(s0 + 0x14) + 0x4C))(s0);
        *(s32 *)(base + idx * 0x470 + 0x2C) = 0;
    }
    func_L00_0066D220(5, 0, arg0);
}
