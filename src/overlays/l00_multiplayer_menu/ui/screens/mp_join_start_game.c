#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char name[15][16];
    u8 player_skins[10];
    u8 player_colors[10];
    u8 f104[0x1A4 - 0x104];
    s16 map_level;
    u8 count;
} MatchSetup;

typedef struct {
    u8 pad0[0x58];
} Block;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[8];
    s32 f20;
} Front;

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    s32 e[8];
    s32 f[8];
    s32 g[8];
    s32 h[8];
    s32 i[8];
    u8 j[8];
    u8 k[8];
    s32 slot[4];
} Players;

typedef struct {
    u8 pad0[0x18];
    s32 a[4];
    s32 b[4];
    s32 c[4];
    s32 d[4];
    s32 e[4];
    s32 f[4];
    s32 g[4];
    s32 h[4];
    s32 i[4];
    u8 j[4];
    u8 pad[8];
    u8 k[8];
} Picks;

typedef struct {
    u8 pad0[0x5C0];
} Record;

typedef struct MpJoinMenu MpJoinMenu;

typedef struct {
    u8 pad0[0x140];
    void (*refresh)(MpJoinMenu *);
} MenuVtable;

struct MpJoinMenu {
    u8 pad0[0x58];
    MenuVtable *vt;
    u8 pad5C[0x264 - 0x5C];
    s32 ids[4];
    s32 slot_skins[4];
    s32 slot_colors[4];
    u8 slot_ready[4];
};

extern char *text_get(s32);
extern s32 mp_join_player_count(MpJoinMenu *);
extern char *libc_strcpy(char *, char *);
extern void mp_skin_packs_unpack(void);
extern void level_change_request(s32, s32, s32);

extern MatchSetup *match_setup;
extern Block *match_rules;
extern Block net_game_settings;
extern char mp_join_empty_player_name[];
extern Front online_session_state;
extern Players player_option_slots;
extern Picks game_settings;
extern Record main_pad[];
extern Record *lobby_player_pads[2];
extern s32 control_layout[];
extern s32 *hero_count_ptr;

/* Leaves the player menu: clears the names of the empty slots, copies each chosen player's name, team and stored settings
 * into the game tables, marks the remaining slots free and starts the next screen. */
void mp_join_start_game(MpJoinMenu *menu) {
    char *labels[4] = {text_get(0xFF5), text_get(0xFF6), text_get(0xFF7), text_get(0xFF8)};
    s32 i;
    s32 slot;
    s32 n;
    s32 id;
    Record *rec;
    s32 time;
    s32 count;

    for (i = 0; i < 4; i++) {
        if (~menu->ids[i] == 0 || menu->slot_ready[i] == 0) {
            *match_setup->name[i] = mp_join_empty_player_name[0];
        }
    }
    slot = -1;
    n = 0;
    count = mp_join_player_count(menu);
    online_session_state.f14 = count;
    online_session_state.f20 = count;
    match_setup->count = count;
    for (; n < match_setup->count; n++) {
        do {
            slot++;
        } while (menu->ids[slot] == -1);
        libc_strcpy(match_setup->name[n], labels[n]);
        match_setup->player_skins[n] = menu->slot_skins[slot];
        match_setup->player_colors[n] = menu->slot_colors[slot];
        match_setup->f104[n] = 0;
        *match_rules = net_game_settings;
        id = menu->ids[slot];
        rec = &main_pad[id];
        game_settings.a[n] = player_option_slots.a[id];
        game_settings.b[n] = player_option_slots.b[id];
        game_settings.c[n] = player_option_slots.c[id];
        game_settings.d[n] = player_option_slots.d[id];
        game_settings.e[n] = player_option_slots.e[id];
        game_settings.f[n] = player_option_slots.f[id];
        game_settings.g[n] = player_option_slots.g[id];
        game_settings.h[n] = player_option_slots.h[id];
        game_settings.i[n] = player_option_slots.i[id];
        game_settings.j[n] = player_option_slots.j[id];
        lobby_player_pads[n] = rec;
        control_layout[n] = player_option_slots.j[id];
        game_settings.k[id] = player_option_slots.k[id];
        player_option_slots.slot[n] = id;
    }
    for (; n < 4; n++) {
        player_option_slots.slot[n] = -1;
    }
    mp_skin_packs_unpack();
    menu->vt->refresh(menu);
    time = match_setup->map_level;
    if (*hero_count_ptr >= 2 && time <= 59) {
        time += 20;
    }
    level_change_request(time, 0, -1);
}
