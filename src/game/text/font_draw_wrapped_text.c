#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 top;
    s16 bottom;
    s16 left;
    s16 right;
    s16 x;
    s16 y;
    s16 maxWidth;
    s16 height;
    s16 lineHeight;
    u16 flags;
    s16 dx;
    s16 dy;
    s16 shadowX;
    s16 shadowY;
} TextBox;
typedef struct {
    u32 first;
    u32 metrics;
} Glyph;
typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} Kern;
u8 font_snap_unscaled_text = 0;
u8 D_0021ECED = 0;
u8 font_color_codes_enabled = 0;
s32 font_wrap_cache_mode = 0;
u8 font_wrap_keep_width = 0;
extern s32 game_state;
extern Glyph *current_font_glyphs;
extern Kern *current_font_kerning;
extern s32 font_wrap_cached_line_count;
extern s32 screen_info[];
extern s16 font_wrap_line_starts[];
extern s16 font_wrap_line_ends[];
extern s16 font_wrap_line_colors[];
extern s16 font_wrap_line_widths[];
extern u32 font_color_codes[];
extern s32 font_decode_char(const u8 *arg0, s32 arg1, s32 *arg2);
extern s32 font_string_width(const u8 *, s32, f32);
extern void font_draw_string(f32, f32, u64, const u8 *, s32, f32, f32, s32, s32, f32, f32, u64);
extern void gs_add_scissor(s32, s32, s32, s32);

/* Adjustment of the kerning list k for the following glyph, 0 when it has none. */
static inline s32 kerningAdjustment(Kern *k, s32 glyph)
{
    s32 value = 0;

    if (k != 0) {
        s32 i = 0;
        s32 more = 1;

        while (more) {
            if (k[i].glyph == glyph) {
                value = k[i].adjust;
                more = 0;
            }
            if (k[i].last != 0) {
                more = 0;
            } else {
                i++;
            }
        }
    }
    return value;
}

/* Wrap at most len bytes of text to the width of the box at the given scales and store the size
 * of the result in the box. Unless flag 4 asks for the size only, draw the lines that are inside
 * the box in color, with a shadow in shadowColor. `font_wrap_cache_mode` set to 1 keeps the line breaks for
 * the next call, 2 uses the kept ones. */
void font_draw_wrapped_text(TextBox *box, f32 scaleX, f32 scaleY, u64 color, const u8 *text, s32 len,
                   u64 shadowColor)
{
    s16 starts[504];
    s16 ends[504];
    s16 colors[504];
    s32 glyphIndex;
    s32 nextIndex;
    f32 quarter;
    f32 kern;
    s32 width;
    s32 fitted;
    s32 previousLines;
    s32 originalWidth;
    s32 lineCount;
    s32 colorIndex;
    f32 lastWidth;
    s32 again;
    s32 first = 1;
    s32 line;
    s32 i;
    s32 j;
    s32 y;
    u64 alpha;

    quarter = scaleX * 0.25f;
    kern = 0.0f;
    glyphIndex = 0;
    if (game_state != 1 && game_state != 6 && !(box->flags & 0x10)) {
        s32 originX = (s32)((f32)screen_info[2] - (f32)screen_info[0] * 0.5f);
        s32 originY = (s32)((f32)screen_info[3] - (f32)screen_info[1] * 0.5f);

        gs_add_scissor(box->left + originX, box->right - 1 + originX, box->top + originY,
                      box->bottom - 1 + originY);
    }
    D_0021ECED = 1;
    if ((u8)(box->flags ^ 1) & 1) {
        width = box->right - box->x;
    } else {
        s32 leftSpace = box->x - box->left;
        s32 rightSpace = box->right - box->x;

        if (leftSpace < rightSpace) {
            rightSpace = leftSpace;
        }
        width = rightSpace * 2;
    }
    fitted = font_wrap_keep_width;
    previousLines = 0;
    originalWidth = width;
    lineCount = 0;
    colorIndex = 0;
    lastWidth = 0.0f;
    while (font_wrap_cache_mode != 2) {
        s32 scanning;
        s32 offset;

        lineCount = 0;
        scanning = 1;
        first = 1;
        for (offset = 0; scanning && offset != len; offset++) {
            if (text[offset] == 0) {
                scanning = 0;
            } else if (lineCount >= 499) {
                scanning = 0;
            } else {
                f32 x;
                s32 breakAt;
                s32 more;
                s32 nextLine;

                starts[lineCount] = offset;
                nextLine = lineCount + 1;
                colors[lineCount] = colorIndex;
                x = 0.0f;
                breakAt = offset;
                more = 1;
                while (x < (f32)width) {
                    u8 code;

                    if (text[offset] == ' ' || text[offset] < 0x10
                        || (game_state == 9 && text[offset] == '#')) {
                        breakAt = offset;
                    }
                    if (font_color_codes_enabled != 0 && (u8)(text[offset] - 8) < 8) {
                        colorIndex = text[offset] - 8;
                    }
                    code = text[offset];
                    if (code == 0) {
                        scanning = 0;
                        more = 0;
                        offset--;
                    } else if (code == 1 || (game_state == 9 && code == '#')) {
                        more = 0;
                        offset--;
                    } else {
                        Glyph *glyph;

                        offset += font_decode_char(text, offset, &glyphIndex);
                        glyph = (Glyph *)(glyphIndex * 8 + (s32)current_font_glyphs);
                        if (glyph->metrics & 0x1F800000) {
                            f32 bearing = (f32)(s32)(((glyph->first >> 25) + 2) & 0xFC) * quarter;
                            f32 advance = (kern + (f32)(((glyph->metrics >> 29) + 2) & 0xFC)) * quarter
                                          + (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                            f32 glyphWidth = (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;

                            if (first) {
                                first = 0;
                            } else {
                                x -= bearing;
                            }
                            if (offset != len
                                && (font_decode_char(text, offset + 1, &nextIndex), nextIndex != 0)) {
                                x += advance + kern;
                                if (glyph->first & 0xFFF0) {
                                    kern = (f32)kerningAdjustment(
                                        (Kern *)((s32)current_font_kerning + ((glyph->first >> 2) & 0x3FFC)), nextIndex);
                                    kern = kern * quarter;
                                } else {
                                    kern = 0.0f;
                                }
                            } else {
                                x += glyphWidth;
                            }
                        }
                    }
                    offset++;
                    if (!more) {
                        break;
                    }
                }
                if (font_color_codes_enabled != 0 && (f32)width <= x) {
                    if (glyphIndex >= 8) {
                        if (glyphIndex <= 15) {
                            colorIndex = glyphIndex - 8;
                        }
                    }
                }
                ends[lineCount] = breakAt;
                if (ends[lineCount] == starts[lineCount]) {
                    if (x < (f32)width) {
                        ends[lineCount] = offset;
                    } else if (ends[lineCount] + 1 < offset) {
                        ends[lineCount] = offset - 2;
                    } else if (ends[lineCount] < offset) {
                        ends[lineCount] = offset - 1;
                    } else {
                        ends[lineCount] = offset;
                    }
                }
                offset = ends[lineCount];
                if (text[offset] == ' ' || text[offset] < 0x10
                    || (game_state == 9 && text[offset] == '#')) {
                    ends[lineCount]--;
                }
                lineCount = nextLine;
                lastWidth = x;
            }
        }
        again = 0;
        if (fitted == 0 && lineCount >= 2) {
            if (previousLines == 0) {
                if (lastWidth < (f32)(width >> 2)) {
                    previousLines = lineCount;
                    again = 1;
                    width -= (width - (s32)lastWidth) / (lineCount + 1);
                }
            } else if (previousLines < lineCount) {
                again = 1;
                width = originalWidth;
                fitted = 1;
            }
        }
        if (!again) {
            break;
        }
    }
    if (font_wrap_cache_mode != 0) {
        if (font_wrap_cache_mode == 1) {
            font_wrap_cached_line_count = lineCount;
            for (i = 0; i < lineCount && i < 12; i++) {
                font_wrap_line_starts[i] = starts[i];
                font_wrap_line_ends[i] = ends[i];
                font_wrap_line_colors[i] = colors[i];
            }
        } else {
            lineCount = font_wrap_cached_line_count;
            for (j = 0; j < lineCount && j < 12; j++) {
                starts[j] = font_wrap_line_starts[j];
                ends[j] = font_wrap_line_ends[j];
                colors[j] = font_wrap_line_colors[j];
            }
        }
    }
    box->maxWidth = 0;
    box->height = lineCount * box->lineHeight;
    y = box->y;
    if (box->flags & 2) {
        y -= box->height >> 1;
    }
    for (line = 0; line < lineCount; line++, y += box->lineHeight) {
        s32 lineBytes;
        s32 lineWidth;
        s32 hidden = 0;

        if (y + box->lineHeight < box->top) {
            hidden = 1;
        } else if (box->bottom < y) {
            hidden = 1;
        }
        lineBytes = ends[line] - starts[line] + 1;
        if (len > 0 && len < lineBytes) {
            lineBytes = len;
        }
        lineWidth = 0;
        if (font_wrap_cache_mode != 2) {
            lineWidth = font_string_width(text + starts[line], lineBytes, scaleX);
        }
        if (font_wrap_cache_mode != 0) {
            if (font_wrap_cache_mode == 1) {
                font_wrap_line_widths[line] = lineWidth;
            } else {
                lineWidth = font_wrap_line_widths[line];
            }
        }
        if (box->maxWidth < lineWidth) {
            box->maxWidth = lineWidth;
        }
        if (!hidden) {
            if (!(box->flags & 4)) {
                f32 drawX;
                f32 drawY;
                u16 flags;
                u8 savedSnap;

                font_color_codes[0] = color;
                drawY = (f32)y;
                flags = box->flags;
                drawX = (f32)box->x;
                if (flags & 1) {
                    drawX -= (f32)(lineWidth >> 1);
                }
                savedSnap = font_snap_unscaled_text;
                if (flags & 8) {
                    drawX += (f32)box->dx * 0.0625f;
                    drawY += (f32)box->dy * 0.0625f;
                    font_snap_unscaled_text = 0;
                }
                alpha = color & 0xFF000000;
                font_draw_string(drawX, drawY,
                              (font_color_codes[colors[line]] & 0xFFFFFF) | alpha,
                              text + starts[line], lineBytes, scaleX, scaleY, 0,
                              (box->flags >> 5) & 1, (f32)box->shadowX, (f32)box->shadowY,
                              shadowColor);
                font_snap_unscaled_text = savedSnap;
            }
            if (len > 0) {
                len -= lineBytes;
                if (len <= 0) {
                    break;
                }
            }
        }
    }
    D_0021ECED = 0;
    if (game_state != 1 && game_state != 6 && !(box->flags & 0x10)) {
        gs_add_scissor(screen_info[2] - (screen_info[0] >> 1), screen_info[2] + (screen_info[0] >> 1),
                      screen_info[3] - (screen_info[1] >> 1), screen_info[3] + (screen_info[1] >> 1));
    }
    font_wrap_cache_mode = 0;
}
