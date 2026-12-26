#include "common.h"
#include "names/levels.h"

extern s32 mp_clan_history_bytes(s32);
extern void mp_clan_history_setup(s32, s32, s32, s32);

// Once (flag +0x6E clear): take an amount from the +0x2C pool into +0x30 and
// pass it with param to `mp_clan_history_setup`, then raise the flag.
void mp_lobby_setup_clan_history(void *object, s32 param) {
    s32 value;
    if (*(u8 *)((u8 *)object + 0x6E) != 0) return;
    value = mp_clan_history_bytes(*(s32 *)((u8 *)object + 0x30));
    mp_clan_history_setup(*(s32 *)((u8 *)object + 0x3C), *(s32 *)((u8 *)object + 0x30), value, param);
    *(u8 *)((u8 *)object + 0x6E) = 1;
    *(s32 *)((u8 *)object + 0x2C) -= value;
    *(s32 *)((u8 *)object + 0x30) += value;
}
