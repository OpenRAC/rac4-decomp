#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 libc_strcpy(void *, void *);
extern s32 func_0071A3B0(void *);
extern void mp_current_game_store(void);
extern void mp_lobby_slots_restore(void);
extern s32 mp_session_fetch_key(s8 *arg0);
extern u8 *mp_session;
extern u8 online_session_state_short[];
extern u8 local_match_setup_short[];
extern u8 *match_setup;

/* Copies the stored settings block into the session's records, then refreshes the dependent
   state. */
void mp_settings_apply(void) {
    u8 *g;
    u8 *o;
    u8 *s1;
    u8 *s2;
    u8 *s3;
    u8 *s4;

    g = mp_session;
    o = online_session_state_short;
    *(s32 *)(g + 0x14) = 0;
    *(s32 *)(g + 0x10) = 0;
    s1 = *(u8 **)(g + 0x64);
    s3 = *(u8 **)(g + 0x3C);
    s4 = *(u8 **)(g + 0x60);
    s2 = *(u8 **)(g + 0x34);
    s1[0x11E] = o[0x2D5];
    s1[0x11C] = o[0x261];
    *(s32 *)(s1 + 0x94) = *(s32 *)(o + 0x288);
    libc_strcpy(s1 + 0x11, o + 0x266);
    *(s32 *)(s1 + 0x118) = *(s32 *)(o + 0x2AC);
    libc_strcpy(s1 + 0x98, o + 0x28C);
    if (func_0071A3B0(s1) != 0) {
        mp_session_fetch_key((s8 *)s1);
    }
    *(s32 *)s2 = *(s32 *)(o + 0x34);
    libc_strcpy(s2 + 4, o + 0xFE);
    *(s32 *)(s2 + 0x24) = *(s32 *)(o + 0x11C);
    s2[0x28] = o[0x120];
    *(s32 *)s3 = *(s32 *)(o + 0xD8);
    s3[0x30] = o[0xFD];
    libc_strcpy(s3 + 4, o + 0xDC);
    *(s32 *)s4 = *(s32 *)(o + 0x128);
    mp_current_game_store();
    mp_lobby_slots_restore();
    if (match_setup == local_match_setup_short) {
        match_setup = 0;
    }
}
