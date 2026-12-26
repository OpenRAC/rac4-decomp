/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    s32 layout;
    s32 unk10;
    u8 pad14[0xC];
    f32 offset_x;
    f32 offset_y;
    u8 pad28[0x2C];
} PlayerUiRecord;

extern void fill_words(void *p, s32 v, s32 n);
extern void *ui_players_screen_get(void);
extern void ui_player_set_mode(s32 arg0, s32 arg1);
extern void ui_palette_init(void);
extern void ui_ranked_list_init(void);
extern void asset_cache_init(void);
extern void ui_overlays_init(void);
extern void ui_menus_init(void);
extern void ui_widgets_reset(void);
extern void ui_widget_screens_open(void);
extern void gui_id_base_reset(void *arg0);
extern void gui_queue_screen(void *arg0);

extern s32 *hero_count_ptr;
extern s32 current_level;
extern s32 pending_game_state;
extern s32 is_online_game;
extern u8 D_0021EE18;
extern PlayerUiRecord ui_player_records[];

/* Resets the UI state of all four players: clears the records, gives each a viewport layout and
   split-screen offset from the player count and game mode, rebuilds the palette and widgets, and
   puts the players into their starting UI mode. A nonzero argument also opens the widget
   screens. */
void ui_players_init(s32 open_screens) {
    PlayerUiRecord *record = ui_player_records;
    s32 i;
    s32 player;
    s32 player_count;

    fill_words(record, 0, 0x150);
    asset_cache_init();
    ui_palette_init();
    ui_ranked_list_init();
    for (player = 0; player < 4; player++, record++) {
        player_count = *hero_count_ptr;
        if (player >= player_count) {
            record->layout = -1;
            record->unk10 = 0;
            record->offset_x = 0;
            record->offset_y = 0;
            continue;
        }
        switch (is_online_game) {
        case 0:
            if (player_count == 1 || current_level <= 0) {
                record->layout = 0;
                record->unk10 = 0;
                record->offset_x = 0;
                record->offset_y = 0;
            } else {
                record->layout = 1;
                record->unk10 = 0;
                record->offset_x = 0;
                if (player == 1) {
                    record->offset_y = 0.5f;
                } else {
                    record->offset_y = 0;
                }
            }
            break;
        case 1:
            switch (player_count) {
            case 1:
                record->layout = 2;
                record->unk10 = 0x3C;
                record->offset_x = 0;
                record->offset_y = 0;
                break;
            case 2:
                record->layout = 3;
                record->unk10 = 0x5A;
                record->offset_x = 0;
                if (player == 1) {
                    record->offset_y = 0.5f;
                } else {
                    record->offset_y = 0;
                }
                break;
            case 3:
            case 4:
                record->layout = 4;
                record->unk10 = 0x78;
                if (player & 1) {
                    record->offset_x = 0.5f;
                } else {
                    record->offset_x = 0;
                }
                if (player & 2) {
                    record->offset_y = 0.5f;
                } else {
                    record->offset_y = 0;
                }
                break;
            }
            break;
        }
    }
    ui_menus_init();
    if (D_0021EE18 == 0) {
        ui_overlays_init();
    }
    ui_widgets_reset();
    if (open_screens != 0) {
        ui_widget_screens_open();
        gui_id_base_reset(ui_players_screen_get());
        gui_queue_screen(ui_players_screen_get());
    }
    if (D_0021EE18 != 0) {
        ui_player_set_mode(0, 2);
        return;
    }
    if (is_online_game == 0) {
        for (i = 0; i < *hero_count_ptr; i++) {
            ui_player_set_mode(i, 0);
        }
    } else if (current_level == 0 || pending_game_state == 10) {
        for (i = 0; i < *hero_count_ptr; i++) {
            ui_player_set_mode(i, 0);
        }
    } else {
        for (i = 0; i < *hero_count_ptr; i++) {
            ui_player_set_mode(i, 0);
        }
    }
}
