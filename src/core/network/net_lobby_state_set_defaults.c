#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern s8 net_lobby_state_record[];
extern u8 D_0021E018[];

/* Clears the 0x188-byte record at `net_lobby_state_record` and sets its defaults: the two halfwords and the
   byte come from the arguments, several strings are emptied and two ids are set to -1. Always
   returns 1. */
s32 net_lobby_state_set_defaults(s16 value_17a, s16 value_17c, s32 value_23) {
    libc_memset(net_lobby_state_record, 0, 0x188);
    net_lobby_state_record[0x23] = value_23;
    *(s16 *)(net_lobby_state_record + 0x17A) = value_17a;
    *(s16 *)(net_lobby_state_record + 0x17C) = value_17c;
    net_lobby_state_record[0x1] = D_0021E018[0];
    net_lobby_state_record[0x12] = 0;
    net_lobby_state_record[0x13] = 0;
    net_lobby_state_record[0x14] = 0;
    net_lobby_state_record[0x15] = 0;
    net_lobby_state_record[0x16] = 0;
    net_lobby_state_record[0x20] = 0;
    net_lobby_state_record[0x21] = 0;
    *(s32 *)(net_lobby_state_record + 0x18) = 0;
    *(s32 *)(net_lobby_state_record + 0x1C) = 0;
    net_lobby_state_record[0x24] = 0;
    net_lobby_state_record[0x44] = 0;
    net_lobby_state_record[0x64] = 0;
    net_lobby_state_record[0x84] = 0;
    *(s32 *)(net_lobby_state_record + 0xA4) = -1;
    net_lobby_state_record[0xA8] = 0;
    *(s32 *)(net_lobby_state_record + 0xBC) = -1;
    *(s32 *)(net_lobby_state_record + 0xC4) = 0;
    net_lobby_state_record[0x168] = 0;
    *(s16 *)(net_lobby_state_record + 0x17E) = 0;
    *(s16 *)(net_lobby_state_record + 0x180) = 0;
    return 1;
}
