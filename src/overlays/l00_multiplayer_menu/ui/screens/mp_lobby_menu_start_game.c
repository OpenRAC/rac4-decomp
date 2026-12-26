#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 names[10][16];
    u8 padA0[0xFA - 0xA0];
    u8 teams[10];
    u8 ids[10];
    u8 pad10E[0x1A4 - 0x10E];
    s16 level;
    u8 player_count;
    u8 pad1A7;
    u8 start_player_count;
    u8 mode;
} MatchSetup;

typedef struct {
    u8 pad00[0x1E];
    s8 f1E;
    u8 pad1F[0x22 - 0x1F];
    s8 f22;
} MatchRules;

typedef struct {
    u8 pad00[0x60];
    s32 players;
} Ui;

typedef struct {
    u8 pad00[0x50];
    void *handle;
} Session;

typedef struct {
    u8 pad00[0x10];
    s32 id;
    u8 pad14[0x34 - 0x14];
    s32 player_id;
    u8 pad38[0x140 - 0x38];
    s32 f140;
} OnlineSessionState;

typedef struct {
    u8 pad000[0x2A0];
    s32 second;
} Screen;

typedef struct {
    s32 f00[10];
    s32 kind;
    s32 f2C[89];
} LadderStats;

/* The options of the eight profiles. */
typedef struct {
    s32 f000[8];
    s32 f020[8];
    s32 f040[8];
    s32 f060[8];
    s32 f080[8];
    s32 f0A0[8];
    s32 f0C0[8];
    s32 f0E0[8];
    s32 f100[8];
    u8 layout_choice[8];
    u8 f128[8];
    s32 used[4];
} PlayerOptionSlots;

/* The options of the local players. */
typedef struct {
    s32 f00[4];
    s32 f10[4];
    s32 f20[4];
    s32 f30[4];
    s32 f40[4];
    s32 f50[4];
    s32 f60[4];
    s32 f70[4];
    s32 f80[4];
    u8 layout_choice[12];
    u8 f9C[8];
} PlayerControlOptions;

extern void libc_memset(void *, s32, u32);
extern void level_change_request(s32, s32, s32);
extern void voice_timer_stop(void);
extern void voice_timer_start(s32);
extern void voice_set_team_channel(s32);
extern void mp_skin_packs_unpack(void);
extern void mp_listed_players_add_from_match(Screen *);
extern s32 mp_ladder_write_stats(void *, s32, LadderStats *);
extern s32 mp_ladder_read_stats(void *, s32, s32, LadderStats *);

extern s32 control_layout[];
extern PlayerControlOptions player_control_options;
extern OnlineSessionState online_session_state;
extern PlayerOptionSlots player_option_slots;
extern s32 net_id_scramble_key;
extern s32 *hero_count_ptr;
extern MatchSetup *match_setup;
extern MatchRules *match_rules;
extern Ui *mp_menu_manager;
extern Session *mp_session;

/* One option of a profile. */
static inline s32 at(s32 *table, s32 i)
{
    return table[i];
}

/* The byte of a table for one team. */
static inline u8 *slot_of(u8 *table, s32 i)
{
    return table + i;
}

/* Start the game that the staging screen shows: hand the profiles of the local players over, enter the level, start the
 * checksum of the players' names and tell the server when the game counts: at least two players in two teams, and no
 * machine with players in both. */
void mp_lobby_menu_start_game(Screen *screen)
{
    s32 slots[4];
    u8 seen[10];
    s32 valid;
    s32 players;
    s32 teams;
    s32 m;
    s32 n;
    s32 level;
    s32 count;
    s32 place;
    s32 i;
    s32 j;
    s32 k;

    if (match_setup != 0) {
        mp_skin_packs_unpack();
        mp_listed_players_add_from_match(screen);
        match_setup->start_player_count = match_setup->player_count;
        level = match_setup->level;
        if (*hero_count_ptr >= 2 && level < 0x3C) {
            level += 0x14;
        }
        voice_timer_stop();
        voice_timer_start(0);
        if (!((match_setup->mode == 2 && (match_rules->f1E == 0 || match_rules->f22 == 0)) || match_setup->mode == 3 || match_setup->mode == 4)) {
            voice_set_team_channel(0);
        }
        count = mp_menu_manager->players;
        slots[0] = 0;
        if (count >= 2) {
            slots[1] = screen->second;
        }
        place = 0;
        for (i = 0; i < count; i++) {
            s32 slot = slots[i];
            s32 number;

            number = -1;
            for (j = 0; j < 10; j++) {
                if (match_setup->ids[j] == online_session_state.id) {
                    number++;
                    if (number == i) {
                        place = j;
                        break;
                    }
                }
            }
            player_control_options.f00[i] = player_option_slots.f000[slot];
            player_control_options.f10[i] = at(player_option_slots.f020, slot);
            player_control_options.f20[i] = at(player_option_slots.f040, slot);
            player_control_options.f30[i] = at(player_option_slots.f060, slot);
            player_control_options.f40[i] = at(player_option_slots.f080, slot);
            player_control_options.f50[i] = at(player_option_slots.f0A0, slot);
            player_control_options.f60[i] = at(player_option_slots.f0C0, slot);
            player_control_options.f70[i] = at(player_option_slots.f0E0, slot);
            player_control_options.f80[i] = at(player_option_slots.f100, slot);
            player_control_options.layout_choice[place] = player_option_slots.layout_choice[slot];
            control_layout[place] = player_option_slots.layout_choice[slot];
            player_control_options.f9C[slot] = player_option_slots.f128[slot];
            player_option_slots.used[i] = slot;
        }
        level_change_request(level, 0, -1);
        online_session_state.f140 = 0;
        net_id_scramble_key = -1;
        for (k = 0; k < 16 && match_setup != 0; k++) {
            net_id_scramble_key ^= ((u8 *)match_setup)[k];
            for (j = 7; j >= 0; j--) {
                net_id_scramble_key = (net_id_scramble_key & 1) ? (net_id_scramble_key >> 1) ^ 0xEDB88320 : net_id_scramble_key >> 1;
            }
        }
        valid = 1;
        players = 0;
        teams = 0;
        libc_memset(seen, 0, 10);
        for (m = 0; m < 10; m++) {
            if (match_setup->names[m][0] != 0) {
                s32 team = match_setup->teams[m];
                s32 id;

                players++;
                if (*slot_of(seen, team) == 0) {
                    *slot_of(seen, team) = 1;
                    teams++;
                }
                id = match_setup->ids[m];
                for (n = m + 1; n < 10; n++) {
                    if (match_setup->names[n][0] != 0 && match_setup->ids[n] == id && match_setup->teams[n] != team) {
                        valid = 0;
                        break;
                    }
                }
            }
        }
        if (valid == 0 || players == 1 || teams == 1) {
            valid = 0;
        }
        if (valid) {
            LadderStats info;
            void *handle = mp_session->handle;

            if (mp_ladder_read_stats(handle, online_session_state.player_id, 0, &info) != 0) {
                info.kind = match_setup->mode + 0x100;
                mp_ladder_write_stats(handle, 0, &info);
            }
        }
    }
}
