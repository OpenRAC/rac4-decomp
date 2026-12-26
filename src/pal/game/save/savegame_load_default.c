#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game;
extern s32 disc_file_table_pal[];
extern u8 control_layout[];
extern u8 game_settings[];
extern s32 current_level;
extern s32 memcard_state_pal[];
extern void work_buffer_get(s32, void *);
extern void disc_read_wait_update_streams(s32);
extern void disc_read_wait(s32);
extern s32 disc_read_blocking_pal(s32, s32, s32, s32, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void savegame_unpack(s32);
extern void memcard_request_clear(s32);

/* Outside `is_online_game` mode 1, reads the default save image from disc and loads it over the game
   state while keeping two settings blocks, sets `current_level` to 1, deselects the save slot and
   drops request bit 0x200. */
void savegame_load_default(void) {
    u8 workspace[0x110];
    u8 *buffer_ptr;
    s32 arg;
    s32 image;
    s32 *toc;
    if (is_online_game == 1) {
        return;
    }
    buffer_ptr = workspace + 0x100;
    toc = disc_file_table_pal;
    work_buffer_get(toc[0x664 / 4] << 11, buffer_ptr);
    disc_read_wait_update_streams(1);
    disc_read_wait(1);
    arg = toc[0x660 / 4] + toc[0x64C / 4];
    disc_read_blocking_pal(0, *(s32 *)buffer_ptr, arg, toc[0x664 / 4], 0, 0, 0);
    image = *(s32 *)buffer_ptr;
    image += *(s32 *)(image + 0x10);
    copy_aligned(workspace, control_layout, 0x28);
    copy_aligned(workspace + 0x30, game_settings, 0xC4);
    savegame_unpack(image);
    copy_aligned(control_layout, workspace, 0x28);
    copy_aligned(game_settings, workspace + 0x30, 0xC4);
    current_level = 1;
    if (memcard_state_pal[0x1E4 / 4] != 0) {
        memcard_state_pal[0x1E4 / 4] = 0;
    }
    if (*(s16 *)((u8 *)memcard_state_pal + 0x18) >= 0) {
        *(s16 *)((u8 *)memcard_state_pal + 0x18) = -1;
    }
    memcard_request_clear(7);
}
