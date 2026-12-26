#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char names[10][16];
    u8 padA0[0x104 - 0xA0];
    u8 ids[10];
    u8 pad10E[0x174 - 0x10E];
    s32 player_ids[10];
} Type1;
typedef struct {
    s32 player_id;
    s32 age;
    s32 name[4];
} Type2;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x7F9 - 0x14];
    u8 slot_tags[10];
} Type3;
extern char *libc_strcpy(char *, char *);
extern Type1 *match_setup;
extern Type3 online_session_state_short[];
extern Type2 mp_listed_players_short[];

/* Ages the slot table, tags each team slot, and gives a free slot to a team that is not in the table yet */
void mp_listed_players_add_from_match(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 found;
    s32 best;
    s32 idx;

    if (match_setup != 0) {
        for (k = 0; k < 11; k++) {
            mp_listed_players_short[k].age++;
        }
        for (i = 0; i < 10; i++) {
            if (match_setup->ids[i] == 0xFF) {
                online_session_state_short[0].slot_tags[i] = 2;
            } else {
                online_session_state_short[0].slot_tags[i] = 0;
            }
            if (match_setup->ids[i] != 0xFF && match_setup->ids[i] != online_session_state_short[0].f10) {
                found = 0;
                best = 0;
                idx = -1;
                for (j = 0; j < 11; j++) {
                    if (mp_listed_players_short[j].player_id == match_setup->player_ids[i]) {
                        mp_listed_players_short[j].age = 1;
                        found = 1;
                    }
                    if (best < mp_listed_players_short[j].age) {
                        best = mp_listed_players_short[j].age;
                        idx = j;
                    }
                    if (mp_listed_players_short[j].player_id < 0) {
                        idx = j;
                        break;
                    }
                }
                if (!found && idx >= 0) {
                    mp_listed_players_short[idx].player_id = match_setup->player_ids[i];
                    mp_listed_players_short[idx].age = 1;
                    libc_strcpy((char *)mp_listed_players_short[idx].name, match_setup->names[i]);
                }
            }
        }
    }
}
