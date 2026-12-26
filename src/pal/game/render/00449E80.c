#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 start, end, offset[7];
} Cue;

typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x40];
    Cue *subtitles;
} Playback;

typedef struct {
    u8 pad00[6];
    u8 enabled;
    u8 pad07[0xB3-7];
    u8 widescreen;
    u8 padB4[9];
    u8 language;
} Settings;

typedef struct {
    s16 limits[4], x, y, width, height, size, flags, pad[2];
} Layout;

extern Playback level_load_state;
extern Settings game_settings;
extern s32 screen_info[];
extern void text_window_init_pal(void *, int, int, int, int, int, int, int, int);
extern void font_draw_wrapped_default_font(void *, u64, void *, s32);
extern s32 font_draw_centered_default_font(s32, s32, u64, const u8 *, s32);
extern void font_draw_left_default_font(s32, s32, s32, void *, s32);
extern u32 libc_strlen(const char *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

static inline s32 frame(s16 time)
{
    return (time * 5 + 2) / 6;
}

static inline s32 distance(s32 last, s32 before)
{
    return last - before;
}

static inline u32 pack_color(u32 r, u32 g, u32 b, u32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

/* Draws the subtitles whose time span (scaled by 5/6) holds the current frame: text marked with * is
 * shown always, plain text only when enabled, in a box when it is shorter than 150 characters. */
void func_00449E80(void)
{
    Cue *cue, *end;
    s32 language;
    s32 line;
    Layout layout;

    if (!level_load_state.subtitles)
        return;
    language = 5;
    if (game_settings.language >= 2 && game_settings.language <= 5)
        language = game_settings.language - 1;
    end = (Cue *)((u8 *)level_load_state.subtitles + level_load_state.subtitles->offset[0]);
    cue = level_load_state.subtitles;
    line = 208;
    for (; cue < end; cue++) {
        if (level_load_state.frame >= frame(cue->start) && level_load_state.frame <= frame(cue->end)) {
            if (game_settings.enabled || ((u8 *)level_load_state.subtitles + cue->offset[language])[0] == '*') {
                if (((u8 *)level_load_state.subtitles + cue->offset[language])[0] == '*') {
                    s32 y = 64;
                    s32 alpha = 0xB0000000;
                    if (((u8 *)level_load_state.subtitles + cue->offset[language])[1] != '*')
                        y = screen_info[1] - 200;
                    else if (game_settings.widescreen)
                        y = 24;
                    if (frame(cue->end) - level_load_state.frame < 18)
                        alpha = (u32)(distance(frame(cue->end), level_load_state.frame - 1)) << 27;
                    else if (level_load_state.frame - frame(cue->start) < 18)
                        alpha = (u32)(distance(level_load_state.frame, frame(cue->start) - 1)) << 27;

                    if (((u8 *)level_load_state.subtitles + cue->offset[language])[1] != '*') {
                        font_draw_centered_default_font(256, line, (s32)(alpha | 0xE0E0E0), ((u8 *)level_load_state.subtitles + cue->offset[language]) + 1, -1);
                        line += 20;
                    } else {
                        font_draw_left_default_font(32, y, alpha | 0xE0E0E0, ((u8 *)level_load_state.subtitles + cue->offset[language]) + 2, -1);
                    }
                } else {
                    s32 y = screen_info[1] - (game_settings.widescreen ? 54 : 100);
                    s32 alpha = 128;
                    if (frame(cue->end) - level_load_state.frame < 8)
                        alpha = (distance(frame(cue->end), level_load_state.frame - 1)) << 4;
                    else if (level_load_state.frame - frame(cue->start) < 8)
                        alpha = (distance(level_load_state.frame, frame(cue->start) - 1)) << 4;
                    {
                    text_window_init_pal(&layout, 200, 420, 40, 472, 256, y, 18, 7);
                    {
                    s32 h, w;
                    s32 packed;
                    u64 color;

                    packed = alpha + (alpha >> 1);
                    packed = packed | (packed << 8) | (packed << 16) | (alpha << 24);
                    color = packed;
                    font_draw_wrapped_default_font(&layout, color, ((u8 *)level_load_state.subtitles + cue->offset[language]), -1);
                    layout.y -= 4;
                    h = (layout.height >> 1) + 5;
                    w = (layout.width >> 1) + 10;
                    if (layout.y + h > screen_info[1] - 20)
                        layout.y = screen_info[1] - 20 - h;
                    layout.flags &= ~4;
                    if (libc_strlen(((char *)level_load_state.subtitles + cue->offset[language])) < 150) {
                        draw_rounded_box(layout.y - h, layout.y + h, 256 - w, 256 + w, (alpha >> 1) + (alpha >> 2), 0x40404);
                        font_draw_wrapped_default_font(&layout, color, ((u8 *)level_load_state.subtitles + cue->offset[language]), -1);
                    }
                    }
                    }
                    break;
                }
            }
        }
    }
}
