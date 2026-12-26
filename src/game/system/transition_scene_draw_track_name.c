#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 elapsed_frames;
} LevelLoadState;

typedef struct {
    u8 pad0[0x10];
    char title[0x40];
    u8 advance_done;
    u8 is_ending;
} MessageScreen;

extern s32 D_001D3F44[];
extern s32 font_current;
extern LevelLoadState level_load_state;
extern MessageScreen message_screen;
extern void texture_uploads_frame_begin(s32);
extern void dma_close_draw_section(void);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void font_select(s32);
extern s32 font_string_width(const char *, s32, f32);
extern void font_draw_string(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void gs_add_register_write(s32, u64, s32);
extern void transition_scene_draw(void);

/* Draws the name of the current track in a dark box at the lower left; both fade in from the thirtieth frame on. */
void transition_scene_draw_track_name(void) {
    s32 font;
    s32 width;
    s32 bottom;
    s32 alpha;
    s32 shade;
    u64 color;
    s32 left;

    transition_scene_draw();
    if (message_screen.is_ending != 0 && level_load_state.elapsed_frames > 30) {
        font = font_current;
        font_select(0);
        width = font_string_width(message_screen.title, -1, 1.2f);
        bottom = D_001D3F44[0];
        left = bottom - 0x5A;
        texture_uploads_frame_begin(1);
        alpha = level_load_state.elapsed_frames - 30;
        alpha <<= 1;
        if (alpha > 160) {
            alpha = 160;
        }
        color = (alpha << 24) | 0xC37A33;
        shade = alpha > 64 ? 64 : alpha;
        gs_add_register_write(0x42, 0x8000000044UL, 0);
        gs_add_register_write(0x47, 0x33001, 0);
        draw_rounded_box(bottom - 0x5C, bottom - 0x45, 0x56, width + 0x5E, shade, 0);
        font_draw_string(90.0f, left, 1.2f, 1.2f, color, message_screen.title, -1, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        font_select(font);
        dma_close_draw_section();
    }
}
