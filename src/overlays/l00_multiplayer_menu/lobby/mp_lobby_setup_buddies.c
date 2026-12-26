#include "common.h"
#include "names/levels.h"

extern s32 mp_buddies_storage_bytes(s32);
extern void mp_buddies_setup(s32, s32, s32, s32);

// Once (flag +0x6D clear): take an amount from the +0x2C pool into +0x30 and
// pass it with param to `mp_buddies_setup`, then raise the flag.
void mp_lobby_setup_buddies(void *object, s32 param) {
    s32 value;
    if (*(u8 *)((u8 *)object + 0x6D) != 0) return;
    value = mp_buddies_storage_bytes(*(s32 *)((u8 *)object + 0x30));
    mp_buddies_setup(*(s32 *)((u8 *)object + 0x38), *(s32 *)((u8 *)object + 0x30), value, param);
    *(u8 *)((u8 *)object + 0x6D) = 1;
    *(s32 *)((u8 *)object + 0x2C) -= value;
    *(s32 *)((u8 *)object + 0x30) += value;
}
