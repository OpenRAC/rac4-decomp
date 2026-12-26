#include "common.h"
#include "pal/global_0021DE54.h"
#include "pal/message_queue.h"
#include "pal/card_state_001719C8.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 D_L00_0021DDB4;
extern s32 game_frame_count, queued_game_state_full, frame_counter;
extern u8 D_0017123E[], language_setting[];
extern s32 save_indicator_frames, D_0022228C;
extern u16 D_001F73E4[];
u8 D_L00_0021E26D = 0;

extern void overlay_open_with_callback(s32, s32, void *);
extern s32 game_state_request(s32, s32, s32, s32, u8 *);
extern const char *text_get(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void texture_uploads_frame_begin(s32);
extern void gs_add_register_write_ntsc(s32, u64, s32);
extern s32 hud_id_find_index(s32);
extern void screen_texture_draw(s32, s32, s32, s32, s32, s32);
extern s64 hud_texture_get_tex0(s32);
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, s32, s32, u64, f32);
extern void dma_close_draw_section_ntsc(void);
extern s32 memcard_screen_get_state_level(void);

/* Update the card activity notice, count its first display and draw its rotating icon. */
void save_indicator_update(void)
{
    s32 period;

    if (D_L00_0021DDB4 && game_frame_count > 60) {
        if (!game_state && queued_game_state_full == -2 && frame_counter >= 2 && !D_0017123E[0]) {
            if (((u8 *)first_player_pad)[0x550])
                overlay_open_with_callback(0x1758, 2, 0);
            else
                overlay_open_with_callback(0x194, 2, 0);
            D_L00_0021DDB4 = 0;
        }
        return;
    }
    if (((u32)(memcard_state_pal[0].f1C4 - 15) < 2 || memcard_state_pal[0].f1CC == 15) || save_indicator_frames) {
        if (memcard_state_pal[0].f1D4 || memcard_state_pal[0].f10) {
            memcard_state_pal[0].f1E4 = 0;
            save_indicator_frames = 0;
            return;
        }
        if (save_indicator_frames == -1) {
            if (!game_state) {
                updateRecord(2035);
                save_indicator_frames = 0;
            }
            return;
        }
        if (!game_state && !D_001F73E4[0]) {
            game_state_request(4, 1, 2, 0, 0);
            save_indicator_frames = -1;
            return;
        }
        if ((u32)(game_state - 3) < 2 && !message_records[2035].f0) {
            f32 timeout = 0.35f;
            if (language_setting[0] == 4) timeout = 0.4f;
            message_records[2035].f0++;
            D_L00_0021E26D = 1;
            ui_message_box_open(4, text_get(0x3464), 0, 2, 0, 0, 1, timeout);
            return;
        }
        if (((u32)(memcard_state_pal[0].f1C4 - 15) < 2 || memcard_state_pal[0].f1CC == 15))
            save_indicator_frames = 25;
        else
            save_indicator_frames--;
        period = 55;

        texture_uploads_frame_begin(0);
        gs_add_register_write_ntsc(0x47, 0x2004B, 0);
        if (D_L00_0021E26D) {
            s32 y = 172;
            f32 size;
            f32 angle, center;

            switch (language_setting[0]) {
            case 3: y = 200; break;
            case 4: y = 178; break;
            case 5: y = 190; break;
            }
            size = 272.0f;
            screen_texture_draw(hud_id_find_index(30001), 223, y, 64, 64, 128);
            angle = (f32)(D_0022228C % 55) * -6.2831854820251465f / 55.0f;
            center = (f32)((y + 32) << 4);
            gfx_draw_rotated_sprite(4080.0f, center, size, size, 64, 64, hud_texture_get_tex0(hud_id_find_index(30002)), angle);
        } else {
            f32 size = 272.0f;
            f32 angle;
            screen_texture_draw(hud_id_find_index(30001), 425, 250, 64, 64, 128);
            angle = (f32)(D_0022228C % period) * -6.2831854820251465f / (f32)period;
            gfx_draw_rotated_sprite(7312.0f, 4512.0f, size, size, 64, 64, hud_texture_get_tex0(hud_id_find_index(30002)), angle);
        }
        dma_close_draw_section_ntsc();
        if (memcard_screen_get_state_level() == 3)
            save_indicator_frames = 0;
    } else {
        D_L00_0021E26D = 0;
    }
}
