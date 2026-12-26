#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x6A0];
    char map_name[0x20];
    char game_name[0x3A8];
    u8 fA68;
    u8 fA69;
} LoadingScreen;
typedef struct {
    s32 offset;
    s32 size;
} Page;
typedef struct {
    u8 pad0[0xC3CC];
    s32 base;
    u8 padC3D0[8];
    Page pages[1];
} Table;
typedef struct {
    u8 pad0[0x1A4];
    s16 map_id;
} MatchSetup;
typedef struct {
    u8 pad0[0x19C];
    char game_name[0x258 - 0x19C];
    s32 f258;
} OnlineSessionState;

extern LoadingScreen loading_screen;
extern Table disc_file_table;
extern s32 memory_layout[];
extern OnlineSessionState online_session_state;
extern u8 loading_screen_empty_string[];
extern s32 is_online_game[2];
extern MatchSetup *match_setup;
s32 pending_tip_id = 0;
s32 loading_screen_image_vram_address = 0;
u8 loading_screen_image_upload_pending = 0;
s32 loading_screen_image_buffer = 0;
extern void transition_scene_load(s32, s32);
extern void random_seed_set(s32);
extern s32 rand_int(s32, s32);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32, u32, u32, u32, u32, s32, s32);
extern void voice_headset_update(void);
extern void net_update(void);
extern char *loading_screen_map_name_get(s32);
extern char *libc_strcpy(char *, const char *);
extern char *text_get(s32);
extern void loading_screen_build_match_text(void);
extern void loading_screen_build_rules_text(void);
extern void loading_screen_moby_create(void);

/* Opens the given screen: loads its picture if it has one and fills in its name strings. */
s32 loading_screen_open(s32 mode)
{
    s32 page;
    s32 count;

    pending_tip_id = 0;
    transition_scene_load(0, 0);
    count = CpuGetCount();
    CpuSyncP();
    random_seed_set(count);
    loading_screen.fA69 = 1;
    switch (mode) {
    case 1:
        page = 0;
        break;
    case 2:
        page = 1;
        break;
    case 4:
        page = 2;
        break;
    case 5:
        page = 3;
        break;
    case 6:
        page = 4;
        break;
    case 7:
        page = 5;
        break;
    case 8:
        page = 6;
        break;
    case 10:
        page = 7;
        break;
    case 11:
        page = 8;
        break;
    case 13:
        page = 9;
        break;
    case 14:
        page = 10;
        break;
    default:
        page = rand_int(0, 10);
        loading_screen.fA69 = 0;
        break;
    }
    loading_screen_image_vram_address = 0;
    loading_screen_image_buffer = 0;
    loading_screen_image_upload_pending = 0;
    if (page != -1) {
        disc_read_wait(1);
        disc_read_blocking(0, memory_layout[0xA8 / 4], disc_file_table.pages[page].offset + disc_file_table.base, disc_file_table.pages[page].size, 0, 0, 0);
        loading_screen_image_upload_pending = 1;
        loading_screen_image_buffer = memory_layout[0xA8 / 4];
    }
    loading_screen.fA68 = 1;
    if (is_online_game[0] == 1) {
        voice_headset_update();
        net_update();
    }
    if (loading_screen.fA69) {
        libc_strcpy(loading_screen.map_name, loading_screen_map_name_get(match_setup->map_id));
        if (online_session_state.f258 == 0) {
            libc_strcpy(loading_screen.game_name, online_session_state.game_name);
        }
        if (loading_screen.fA68) {
            loading_screen_build_match_text();
            loading_screen_build_rules_text();
        }
    } else {
        libc_strcpy(loading_screen.map_name, text_get(0x1A5A));
        loading_screen.game_name[0] = loading_screen_empty_string[0];
    }
    loading_screen_moby_create();
    return 1;
}
