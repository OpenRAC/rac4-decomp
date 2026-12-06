#include "common.h"

typedef struct {
    u8 pad[0x7E8];
    s32 f7E8[3];
} Type1;

/* Filter an incoming flag based on player and object state. */
s32 func_L00_006B7FE4(u8 *p, s32 slot, s32 arg2, s32 unused3, s32 unused4, s32 flag) {
    s32 value;
    s32 type = *(s32 *)(p + 0x2318);
    s32 state;
    u8 id;
    f32 magnitude;

    value = p[0x2671];
    if (value == 2) {
        state = *(s32 *)(p + 0x25D4);
        if (type != 2) {
            goto check_slot;
        }
    }
    state = *(s32 *)(p + 0x25D4);
    if (type == 0xF && state != 6 && slot == 0) {
check_slot:
        if (((Type1 *)p)->f7E8[slot] == 0 || *(s32 *)(p + 0x7F4) != 0) {
            flag = 1;
        }
    }
    if (flag && arg2 >= 0x16) {
        flag = 1;
    }
    if (state == 0xF && type == 2) {
        flag = 0;
    }
    value = *(s32 *)(p + 0x2EF0);
    magnitude = *(f32 *)(p + 0x2E20);
    id = ((u8 *)value)[0x54];
    p = (u8 *)value;
    value = id == 0x3E;
    if (value) {
        flag = 0;
    }
    if (magnitude <= 0.0f) {
        flag = 0;
    }
    if ((u32)(type - 6) < 2 || type == 3 || type == 8 || type == 9 || type == 0x10) {
        id = p[0x54];
        if ((u32)(id - 0x5B) < 2) {
            flag = 0;
            goto done;
        }
    }
    if (type == 5 && (u32)(p[0x54] - 0x5E) < 2) {
        flag = 0;
        goto done;
    }
    if (type == 2 && p[0x54] == 0x5D) {
        flag = 0;
        goto done;
    }
    if (type == 0xA || type == 4) {
        if ((u8)(p[0x54] - 0x60) <= 1) {
            flag = 0;
        }
    }
done:
    return flag;
}
