#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32 classId, s32 flags);

u8 *func_00429F80(u8 *source, s32 arg1, u8 *matrix, s32 arg3, s32 arg4)
{
    u8 *object = func_0046C1F0(0x24F0, 0x90);

    if (object != NULL) {
        u8 *state;
        u8 *owner;
        object[0x20] = 1;
        *(u16 *)(object + 0x32) = *(u16 *)(source + 0x32);
        object[0x30] = 0xFF;
        object[0x31] = 1;
        state = *(u8 **)(object + 0xAC);
        *(u128 *)(object + 0x10) = *(u128 *)(source + 0x10);
        owner = *(u8 **)(source + 0xB8);
        if (owner == NULL)
            owner = source;
        *(u8 **)(object + 0xB8) = owner;
        *(u128 *)(object + 0xF0) = *(u128 *)(source + 0xF0);
        *(u128 *)(object + 0xC0) = *(u128 *)(source + 0xC0);
        *(u128 *)(object + 0xD0) = *(u128 *)(source + 0xD0);
        *(u128 *)(object + 0xE0) = *(u128 *)(source + 0xE0);
        *(f32 *)(object + 0x70) = 0.1f;
        state[0x4C] = arg4;
        *(s32 *)(state + 0x44) = 30;
        state[0x4F] = arg3;
        *(u128 *)(state + 0x00) = *(u128 *)(matrix + 0x00);
        *(u128 *)(state + 0x10) = *(u128 *)(matrix + 0x10);
        *(u128 *)(state + 0x20) = *(u128 *)(matrix + 0x20);
        *(u128 *)(state + 0x30) = *(u128 *)(matrix + 0x30);
        *(s32 *)(state + 0x40) = arg1;
        *(s32 *)(state + 0x48) = -1;
        state[0x4D] = 0;
    }
    return object;
}
