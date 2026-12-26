#include "common.h"
#include "names/levels.h"

extern s32 mp_ladder_bytes(s32);
extern void mp_ladder_setup(s32, s32, s32, s32);

// Once (flag +0x78 clear): take an amount from the +0x2C pool into +0x30 and
// pass it with param to `mp_ladder_setup`, then raise the flag.
void mp_lobby_setup_ladder(void *object, s32 param) {
    s32 value;
    if (*(u8 *)((u8 *)object + 0x78) != 0) return;
    value = mp_ladder_bytes(*(s32 *)((u8 *)object + 0x30));
    mp_ladder_setup(*(s32 *)((u8 *)object + 0x50), *(s32 *)((u8 *)object + 0x30), value, param);
    *(u8 *)((u8 *)object + 0x78) = 1;
    *(s32 *)((u8 *)object + 0x2C) -= value;
    *(s32 *)((u8 *)object + 0x30) += value;
}
