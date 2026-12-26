/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u32 position;
    u32 size;
} Glyph;

typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} Kern;

typedef struct {
    s16 width, height;
} PageSize;

typedef struct {
    u8 pad00[0x10];
    u8 pages[16][2];
    u8 pad30[0x10];
    u8 formats[16];
    PageSize sizes[16];
} Font;

typedef struct {
    s32 corner[4];
} Colors;

extern Font *current_font_textures;
extern Glyph *current_font_glyphs;
extern Kern *current_font_kerning;
extern u128 font_gradient_glyph_gif_tag;
extern s32 D_00221270;
extern u8 *display_list_cursor;
extern u32 font_color_codes[];
u8 font_round_scale = 0;
s32 *D_0021ECE4 = 0;
s32 *D_0021ECE8 = 0;
extern u8 font_snap_unscaled_text;
u8 D_0021ECED = 0;
extern u8 font_color_codes_enabled;
extern u64 make_tex0(s32, s32, s32, s32, s32);
extern s32 draw_sprite_gradient(f32, f32, f32, f32, s32, s32, s32, s32, u64 *, u64, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void font_upload_textures(void);
extern s32 font_decode_char(const u8 *, s32, s32 *);
extern s32 font_string_height(const u8 *, s32, f32);
extern s32 font_string_width(const u8 *, s32, f32);

/* Adjustment of the kerning list k for the following glyph, 0 when it has none. */
static inline s32 kerningAdjustment(Kern *k, s32 glyph) {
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

/* Draws a string with a colour per corner of its glyphs, at a position with the given scales and alignment, and optionally a shadow. */
void font_draw_string_gradient(u64 *colors, const u8 *text, s32 length, s32 align, s32 shadow, u64 shadowColor,
                   f32 x, f32 y, f32 scaleX, f32 scaleY, f32 shadowX, f32 shadowY) {
    Colors current;
    Colors base;
    u64 shadowColors[4];
    s32 glyph, next;
    s32 ok;
    s32 first;
    s32 page;
    u64 texture;
    s32 snap;
    s32 width, height;
    s32 i;
    s32 count;
    u8 *packet;
    Glyph *g;
    f32 quarterX, quarterY;
    f32 kerning;
    f32 glyphWidth, glyphHeight, step, lead, offsetY;

    quarterX = scaleX * 0.25f;
    quarterY = scaleY * 0.25f;
    base.corner[0] = colors[0];
    base.corner[1] = colors[1];
    base.corner[2] = colors[2];
    base.corner[3] = colors[3];
    current = base;
    ok = 1;
    first = 1;
    kerning = 0.0f;
    page = -1;
    texture = 0;
    shadowColors[0] = shadowColor;
    shadowColors[1] = shadowColor;
    shadowColors[2] = shadowColor;
    shadowColors[3] = shadowColor;
    snap = 0;
    if (scaleX == 1.0f && scaleY == 1.0f && font_snap_unscaled_text) {
        snap = 1;
    } else if (font_round_scale) {
        scaleX = (f32)(s32)(scaleX * 10.0f + 0.5f) / 10.0f;
        scaleY = (f32)(s32)(scaleY * 10.0f + 0.5f) / 10.0f;
    }
    font_upload_textures();
    gs_set_register_cached(&D_00221270, 0x47, 0x33001, 0);
    if (D_0021ECED == 0) {
        font_color_codes[0] = colors[0];
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(font_string_width(text, length, scaleX) >> 1);
        break;
    case 2:
        x -= (f32)font_string_width(text, length, scaleX);
        break;
    case 3:
        y -= (f32)(font_string_height(text, length, scaleY) >> 1);
        break;
    case 4:
        width = font_string_width(text, length, scaleX);
        height = font_string_height(text, length, scaleY);
        x -= (f32)(width >> 1);
        y -= (f32)(height >> 1);
        break;
    case 5:
        width = font_string_width(text, length, scaleX);
        height = font_string_height(text, length, scaleY);
        x -= (f32)width;
        y -= (f32)(height >> 1);
        break;
    case 6:
        y -= (f32)font_string_height(text, length, scaleY);
        break;
    case 7:
        width = font_string_width(text, length, scaleX);
        height = font_string_height(text, length, scaleY);
        y -= (f32)height;
        x -= (f32)(width >> 1);
        break;
    case 8:
        width = font_string_width(text, length, scaleX);
        height = font_string_height(text, length, scaleY);
        x -= (f32)width;
        y -= (f32)height;
        break;
    }
    packet = display_list_cursor;
    count = 0;
    display_list_cursor = packet + 0x20;
    for (i = 0; ok && i != length; i++) {
        if (text[i] == 0) {
            ok = 0;
        } else if (text[i] >= 8 && text[i] < 16) {
            if (font_color_codes_enabled) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    current.corner[k] = (s32)(colors[k] & 0xFF000000) | (font_color_codes[text[i] - 8] & 0xFFFFFF);
                }
            }
        } else if (text[i] == 0x20) {
            x += (f32)(((current_font_glyphs[0x20].size >> 29) + 2) & 0xFC) * quarterX
                + (f32)((current_font_glyphs[0x20].size >> 23) & 0x3F) * scaleX;
            kerning = 0.0f;
        } else {
            i += font_decode_char(text, i, &glyph);
            g = &current_font_glyphs[glyph];
            if (g->size & 0x1F800000) {
                s32 row;
                f32 drawX, drawY;
                s32 left, top, shadowLeft, shadowTop;

                if (glyph < 0x20) {
                    s32 k;
                    for (k = 0; k < 4; k++) {
                        s32 alpha = (u32)current.corner[k] >> 24;
                        if (alpha >= 0x41) {
                            colors[k] = 0x80C0C0C0;
                        } else if (alpha >= 0x21) {
                            alpha = (alpha - 0x20) * 3 + 0x20;
                            colors[k] = (s32)((alpha << 24) | 0xC0C0C0);
                        } else {
                            colors[k] = (u32)((current.corner[k] & 0xFF000000) | 0xC0C0C0);
                        }
                    }
                } else {
                    s32 k;
                    for (k = 0; k < 4; k++) {
                        colors[k] = current.corner[k];
                    }
                }
                if (((u16)g->position & 0xF) != page) {
                    Font *font;
                    s32 image, palette;
                    page = (u16)g->position & 0xF;
                    font = current_font_textures;
                    image = font->pages[page][0];
                    palette = font->pages[page][1];
                    texture = make_tex0(D_0021ECE4[image], D_0021ECE8[palette], font->sizes[image].width, font->sizes[image].height,
                                            font->formats[image]);
                }
                glyphWidth = (f32)((g->size >> 23) & 0x3F) * scaleX;
                glyphHeight = (f32)((g->size >> 17) & 0x3F) * scaleY;
                lead = (f32)(s32)(((g->position >> 25) + 2) & 0xFC) * quarterX;
                step = (kerning + (f32)(((g->size >> 29) + 2) & 0xFC)) * quarterX + (f32)((g->size >> 23) & 0x3F) * scaleX;
                row = g->size >> 9;
                row &= 0xFF;
                if (row < 0x80) {
                    offsetY = (f32)row * quarterY;
                } else {
                    offsetY = ((f32)row - 256.0f) * quarterY;
                }
                if (first == 0) {
                    x -= lead;
                } else {
                    first = 0;
                }
                drawX = x + kerning * quarterX;
                drawY = y + offsetY;
                left = (s32)(drawX + 0.5f);
                top = (s32)(drawY + 0.5f);
                shadowLeft = (s32)(drawX + shadowX + 0.5f);
                shadowTop = (s32)(drawY + shadowY + 0.5f);
                if (glyph >= 0x21 && shadow) {
                    if (draw_sprite_gradient((f32)shadowLeft, (f32)shadowTop, glyphWidth, glyphHeight, (g->position >> 16) & 0x1FF, g->size & 0x1FF,
                                      (g->size >> 23) & 0x3F, (g->size >> 17) & 0x3F, shadowColors, texture, snap)) {
                        count++;
                    }
                }
                x += step;
                if (draw_sprite_gradient((f32)left, (f32)top, glyphWidth, glyphHeight, (g->position >> 16) & 0x1FF, g->size & 0x1FF,
                                  (g->size >> 23) & 0x3F, (g->size >> 17) & 0x3F, colors, texture, snap)) {
                    count++;
                }
                kerning = 0.0f;
                if ((g->position & 0xFFF0) && i != length) {
                    font_decode_char(text, i + 1, &next);
                    if (next != 0) {
                        kerning = (f32)kerningAdjustment((Kern *)((u32)current_font_kerning + ((g->position >> 2) & 0x3FFC)), next);
                    }
                }
            }
        }
    }
    if (count != 0) {
        ((u32 *)packet)[0] = (count * 8 + 1) | 0x10000000;
        ((u32 *)packet)[1] = 0;
        ((u32 *)packet)[2] = 0;
        ((u32 *)packet)[3] = (count * 8 + 1) | 0x50000000;
        *(u128 *)(packet + 0x10) = font_gradient_glyph_gif_tag;
        ((u32 *)packet)[4] = count | 0x8000;
        gs_set_register_cached(&D_00221270, 8, 5, 0);
    } else {
        display_list_cursor -= 0x20;
    }
}
