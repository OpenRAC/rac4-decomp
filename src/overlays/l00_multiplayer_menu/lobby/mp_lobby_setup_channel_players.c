#include "common.h"
#include "names/levels.h"

extern s32 mp_channel_player_bytes(s32);
extern void mp_channel_setup_players(s32, s32, s32, s32);

// Once (flag +0x7C clear): take an amount from the +0x2C pool into +0x30 and
// pass it with param to `mp_channel_setup_players`, then raise the flag.
void mp_lobby_setup_channel_players(void *object, s32 param) {
    s32 value;
    if (*(u8 *)((u8 *)object + 0x7C) != 0) return;
    value = mp_channel_player_bytes(*(s32 *)((u8 *)object + 0x30));
    mp_channel_setup_players(*(s32 *)((u8 *)object + 0x60), *(s32 *)((u8 *)object + 0x30), value, param);
    *(u8 *)((u8 *)object + 0x7C) = 1;
    *(s32 *)((u8 *)object + 0x2C) -= value;
    *(s32 *)((u8 *)object + 0x30) += value;
}
