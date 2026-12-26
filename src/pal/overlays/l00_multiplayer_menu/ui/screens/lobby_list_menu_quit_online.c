#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MenuScreen MenuScreen;

typedef struct {
    u8 pad0[0x140];
    void (*exit)(MenuScreen *);
} MenuScreenMethods;

struct MenuScreen {
    u8 pad0[0x58];
    MenuScreenMethods *vtable;
    u8 pad5C[0x218];
    u8 quitting;
};

typedef struct {
    u8 pad0[0x218];
    s32 server_time;
    u8 pad21C[0x34];
    u8 is_host;
} OnlineSessionState;

extern void mp_skin_packs_unpack(void);
extern void net_match_setup_publish(void);
extern void voice_timer_stop(void);
extern void voice_timer_start(s32);
extern void voice_set_team_channel_pal(s32);
extern void level_change_request(s32, s32, s32);
extern OnlineSessionState online_session_state_pal;
extern u8 *D_L00_0021E070;
extern s32 D_001DFC60[];
extern void *lobby_player_pads;
extern u8 main_pad[];
s32 lobby_quit_return_level = 0;
extern s32 net_id_scramble_key;

/* Leaves online play from a menu: marks the menu as quitting, closes the online screens,
   requests the level change and then mixes the first 16 bytes of the level change record into a
   CRC-32 checksum. */
void lobby_list_menu_quit_online(MenuScreen *menu) {
    s32 level;
    s32 i;
    s32 j;
    s32 c;

    menu->quitting = 1;
    mp_skin_packs_unpack();
    if (online_session_state_pal.is_host != 0) {
        D_L00_0021E070[0x10E] = 7;
        *(s32 *)(D_L00_0021E070 + 0x1A0) = online_session_state_pal.server_time;
        net_match_setup_publish();
    }
    D_001DFC60[0] = 0;
    menu->vtable->exit(menu);
    lobby_player_pads = main_pad;
    D_L00_0021E070[0x1A8] = D_L00_0021E070[0x1A6];
    level = lobby_quit_return_level;
    voice_timer_stop();
    voice_timer_start(0);
    if ((u32)(D_L00_0021E070[0x1A9] - 2) >= 3) {
        voice_set_team_channel_pal(0);
    }
    level_change_request(level, 0, -1);
    for (i = 0; i < 16 && D_L00_0021E070 != 0; i++) {
        net_id_scramble_key ^= D_L00_0021E070[i];
        for (j = 7; j >= 0; j--) {
            net_id_scramble_key = (net_id_scramble_key & 1) ? (net_id_scramble_key >> 1) ^ 0xEDB88320 : net_id_scramble_key >> 1;
        }
    }
}
