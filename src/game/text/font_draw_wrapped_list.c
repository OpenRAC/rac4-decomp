/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 top, bottom, left, right;
    s16 x, y;
    s16 width, height;
    s16 lineHeight;
    u16 flags;
    s16 offsetX, offsetY;
} Window;

typedef struct {
    u32 position;
    u32 size;
} Glyph;

typedef struct {
    s32 width, height, x, y;
} Screen;

extern s32 game_state;
extern Glyph *current_font_glyphs;
extern Screen screen_info;
extern u32 font_color_codes[];
u8 D_0021ECED = 0;
extern s32 font_decode_char(const u8 *text, s32 position, s32 *glyph);
extern s32 font_string_width(const u8 *text, s32 length, f32 scale);
extern void font_draw_string(f32 x, f32 y, u64 color, const u8 *text, s32 length, f32 scaleX, f32 scaleY, s32, s32, u64, f32, f32);
extern void gs_add_scissor(s32 left, s32 right, s32 top, s32 bottom);

static inline s32 isLeftAligned(Window *window) {
    return !(*(u8 *)&window->flags & 1);
}

/* Breaks the strings into lines that fit the window, measures them and draws them; reports where the selected string's line went. */
void font_draw_wrapped_list(f32 scale, Window *window, u64 color, u8 **strings, s32 count, s16 selected, u64 selectedColor, s32 *selectedX, s32 *selectedY) {
    s16 starts[500];
    s16 ends[500];
    s16 colors[500];
    u8 *lines[500];
    s32 glyph, next;
    s32 remaining;
    s32 first;
    s32 lineCount;
    s32 j;
    f32 quarter, width;

    if (game_state != 1 && !(window->flags & 0x10)) {
        gs_add_scissor(window->left, window->right - 1, window->top, window->bottom - 1);
    }
    first = 1;
    D_0021ECED = 1;
    remaining = -1;
    quarter = scale * 0.25f;
    if (isLeftAligned(window)) {
        width = (f32)(window->right - window->x);
    } else {
        s32 left = window->x - window->left;
        s32 right = window->right - window->x;
        if (left < right) right = left;
        width = (f32)right;
        width *= 2.0f;
    }
    j = 0;
    do {
        lineCount = 0;
        for (; j < count; j++) {
            u8 *text = strings[j];
            s32 position = 0;
            while (text[position] != 0 && lineCount < 0x1F3) {
                s32 line = lineCount;
                s32 end;
                f32 used;
                lines[line] = text;
                starts[line] = position;
                {
                    s16 *lineColor = colors + line;
                    if (selected < 0) *lineColor = 0;
                    else if (selected != j) *lineColor = 0;
                    else *lineColor = 5;
                }
                used = 0.0f;
                end = position;
                while (used < width) {
                    if (text[position] == 0x20 || text[position] < 0x10 || text[position] == 0x2F) end = position;
                    if (text[position] < 2 || (game_state == 9 && text[position] == 0x23)) break;
                    position += font_decode_char(text, position, &glyph);
                    if (current_font_glyphs[glyph].size & 0x1F800000) {
                        f32 left = (f32)(s32)(((current_font_glyphs[glyph].position >> 25) + 2) & 0xFC) * quarter;
                        if (first) first = 0;
                        else used -= left;
                        used += (f32)((current_font_glyphs[glyph].size >> 23) & 0x3F) * scale;
                        font_decode_char(text, position + 1, &next);
                        if (next >= 0x10) {
                            used += (f32)(((current_font_glyphs[glyph].size >> 29) + 2) & 0xFC) * 0.25f * scale;
                        }
                    }
                    position++;
                }
                ends[line] = end;
                if ((s16)end == starts[line]) ends[line] = position;
                position = ends[line];
                if (text[position] == 0x20 || text[position] < 0x10) ends[line]--;
                lineCount++;
                if (text[position] == 0) break;
                position++;
                if (position == remaining) break;
            }
        }
    } while (0);
    {
        s32 y, i;
        {
            s32 height = lineCount * window->lineHeight;
            window->width = 0;
            window->height = height;
            y = window->y;
            if (window->flags & 2) y -= height >> 1;
        }
        for (i = 0; i < lineCount; i++) {
            if (y + window->lineHeight >= window->top && window->bottom >= y) {
                s32 length = ends[i] - starts[i] + 1;
                s32 pixels;
                if (remaining > 0 && remaining < length) length = remaining;
                pixels = font_string_width(lines[i] + starts[i], length, 1.0f);
                if (window->width < pixels) window->width = pixels;
                if (!(window->flags & 4)) {
                    u16 flags;
                    font_color_codes[0] = color;
                    font_color_codes[5] = selectedColor;
                    flags = window->flags;
                    if (flags & 8) {
                        f32 left, top;
                        u16 middle;
                        if (flags & 1) {
                            left = (f32)(window->x - (pixels >> 1)) + (f32)window->offsetX * 0.0625f;
                            middle = window->x;
                        } else {
                            left = (f32)window->x + (f32)window->offsetX * 0.0625f;
                            middle = window->x;
                        }
                        top = (f32)y + (f32)window->offsetY * 0.0625f;
                        if (colors[i] == 5) {
                            *selectedX = (s16)middle;
                            *selectedY = (s32)top + (s32)((f32)window->lineHeight * 0.5f - 0.5f);
                        }
                        font_draw_string(left, top, font_color_codes[colors[i]], lines[i] + starts[i], length, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (flags & 1) {
                            font_draw_string((f32)(window->x - (pixels >> 1)), (f32)y, font_color_codes[colors[i]], lines[i] + starts[i], length, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            font_draw_string((f32)window->x, (f32)y, font_color_codes[colors[i]], lines[i] + starts[i], length, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (colors[i] == 5) {
                            *selectedX = window->x;
                            *selectedY = y + (s32)((f32)window->lineHeight * 0.5f - 0.5f);
                        }
                    }
                }
                if (remaining > 0) {
                    remaining -= length;
                    if (remaining <= 0) break;
                }
            }
            y += window->lineHeight;
        }
    }
    D_0021ECED = 0;
    if (game_state != 1 && !(window->flags & 0x10)) {
        gs_add_scissor(screen_info.x - (screen_info.width >> 1), screen_info.x + (screen_info.width >> 1),
                      screen_info.y - (screen_info.height >> 1), screen_info.y + (screen_info.height >> 1));
    }
}
