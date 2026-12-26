/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void texture_uploads_frame_begin(s32);
extern void texture_add_upload(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_column(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void screen_fill_color(s32, s32, s32, s32);
extern void dma_close_draw_section(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 background_images[2];
    u8 pad8[0x14];
    u16 load_buffer_index;
    u8 pad1E[4];
    s16 page;
    u8 pad24[2];
    s16 active;
    u8 pad28[4];
    s32 frame;
    s32 duration_frames;
    s32 f34;
    u8 pad38[0x340];
    s32 line_delay_frames;
    s32 slide_frames;
} TextScreenState;

typedef struct {
    u8 pad0[0x18];
    s32 mode;
    s32 line_count;
    u8 pad20[0x28];
    s32 duration_frames;
} TextScreenPage;

extern TextScreenState text_screen_state;
extern TextScreenPage text_screen_pages[];
extern s32 vram_frame_buffer_address[];
extern f32 view_black_fade;

s32 text_screen_fade_frames __attribute__((weak)) = 0;

/* Draws the paged text screen: the loaded background picture, the title and the current page's
   lines with their slide progress, then a black overlay for fading. With the screen inactive it
   only draws the screen fade. */
void text_screen_draw(void) {
    s32 i;
    f32 overlay_alpha;

    if (text_screen_state.active != 0) {
        texture_uploads_frame_begin(0);
        texture_add_upload(text_screen_state.background_images[(s16)(text_screen_state.load_buffer_index ^ 1)] + 0x10, vram_frame_buffer_address[0], 0x200, 0x1A0);
        text_screen_draw_title();

        switch (text_screen_pages[text_screen_state.page].mode) {
            case 0:
                for (i = 0; i < text_screen_pages[text_screen_state.page].line_count; i++) {
                    f32 progress;
                    s32 frame = text_screen_state.frame;
                    s32 fade_frames = text_screen_fade_frames;
                    if (frame < fade_frames) {
                        progress = (f32)frame / (f32)fade_frames;
                    } else {
                        s32 page_frames = text_screen_pages[text_screen_state.page].duration_frames;
                        if (page_frames - fade_frames < frame) {
                            progress = (f32)(page_frames - frame) / (f32)fade_frames;
                        } else {
                            progress = 1.0f;
                        }
                    }
                    text_screen_draw_column(i, progress);
                }
                break;

            case 1:
            case 2:
                {
                    s32 j = 0;
                    while (j < text_screen_pages[text_screen_state.page].line_count) {
                        s32 next = j + 1;
                        f32 progress = 1.0f - ((f32)text_screen_state.frame - (f32)(text_screen_pages[text_screen_state.page].line_count - next) * (f32)text_screen_state.line_delay_frames) / (f32)text_screen_state.slide_frames;
                        text_screen_draw_sliding_line(j, progress);
                        j = next;
                    }
                }
                break;
        }

        overlay_alpha = 0.0f;
        if (text_screen_state.duration_frames == 0) {
            overlay_alpha = 1.0f;
        } else if (text_screen_state.f34 % 3 == 2 && text_screen_state.frame < text_screen_fade_frames) {
            overlay_alpha = 1.0f - (f32)(text_screen_state.frame - 1) / (f32)text_screen_fade_frames;
            overlay_alpha = MIN(overlay_alpha, 1.0f);
            overlay_alpha = MAX(overlay_alpha, 0.0f);
        } else if (text_screen_state.f34 % 3 == 0 && text_screen_state.duration_frames - text_screen_fade_frames < text_screen_state.frame) {
            overlay_alpha = 1.0f - (f32)((text_screen_state.duration_frames - text_screen_state.frame) - 1) / (f32)text_screen_fade_frames;
            overlay_alpha = MIN(overlay_alpha, 1.0f);
            overlay_alpha = MAX(overlay_alpha, 0.0f);
        }

        screen_fill_color(0, 0, 0, (s32)(overlay_alpha * 255.0f));
        dma_close_draw_section();
    } else {
        screen_fill_color(0, 0, 0, (s32)(view_black_fade * 128.0f));
    }
}
