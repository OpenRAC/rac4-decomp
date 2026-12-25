#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xFA];
    u8 unkFA[0xA];
    u8 unk104[0xA];
} T;

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x2C - 0x14];
    s32 unk2C;
} S;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} U;

extern S online_session_state;
extern T *match_setup;
extern U D_2120D0;
extern s32 dme_configure_voice(s32 arg0, s32 arg1);

/* Selects who hears the local player: a non-zero argument sends voice to everyone (channel 0),
   zero to the player's team only. Updates the team from the session first. */
void func_00162760(s32 to_everyone) {
    s32 connection;
    s32 i;

    connection = online_session_state.unk8;
    if (connection == 0) {
        connection = online_session_state.unkC;
        if (connection == 0) {
            return;
        }
    }
    if (match_setup == 0) {
        return;
    }
    for (i = 0; i < 0xA; i++) {
        if (match_setup->unk104[i] == online_session_state.unk10) {
            online_session_state.unk2C = match_setup->unkFA[i];
            break;
        }
    }
    if (to_everyone != 0) {
        if (D_2120D0.unk14 != 0) {
            D_2120D0.unk14 = 0;
            dme_configure_voice(connection, 0);
        }
    } else {
        if (D_2120D0.unk14 == 0) {
            D_2120D0.unk14 = online_session_state.unk2C + 1;
            dme_configure_voice(connection, D_2120D0.unk14);
        }
    }
}
