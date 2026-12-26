#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 player_names[10][16];
    u8 clan_tags[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 ready_states[10];
} MatchSetup;

extern s32 mp_lobby_slot_is_local(s32 arg0, s32 arg1, s32 *arg2);
extern void mp_room_slot_update(u8 *, s32, u8 *, s32, s32, s32, u8 *);
extern u8 *mp_session;
extern MatchSetup *match_setup;

/* when the helper succeeds, mark entry arg1 of the table with state 6 and report it to `mp_room_slot_update` */
void mp_lobby_menu_set_ready(s32 arg0, s32 arg1) {
    s32 buf;
    u8 *first;
    MatchSetup *tbl;

    if (mp_lobby_slot_is_local(arg0, arg1, &buf) != 0) {
        first = *(u8 **)(mp_session + 0x48);
        match_setup->ready_states[arg1] = 6;
        tbl = match_setup;
        mp_room_slot_update(first, arg1, tbl->player_names[arg1], tbl->fF0[arg1], tbl->fFA[arg1], tbl->ready_states[arg1],
                          tbl->clan_tags[arg1]);
    }
}
