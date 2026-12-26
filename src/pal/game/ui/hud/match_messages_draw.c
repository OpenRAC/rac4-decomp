#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 hud_hidden[];
extern s32 *hero_count_ptr;
extern s32 font_current;
extern s32 match_message_count;
extern char match_message_lines[][0x30];
extern void font_select(s32);
extern s32 libc_strlen(const char *);
extern void font_draw_scaled(u64 color, const char *first, s32 second, f32 x, f32 y, f32 depth);

/* Draws the active match message lines, with position and scale picked by the number of local
   players. */
s32 match_messages_draw(void) {
    s32 y;
    s32 step;
    f32 scale;
    s32 previous_font;
    s32 i;

    if (hud_hidden[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 15;
    switch (*hero_count_ptr) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 12;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        y = 0xA8;
        scale = 0.8f;
        step = 12;
        break;
    }
    previous_font = font_current;
    if (*hero_count_ptr >= 2) {
        font_select(0);
    }
    for (i = 0; i < match_message_count; i++) {
        f32 fy = y;
        font_draw_scaled((s32)0x90FFFFFF, match_message_lines[i], libc_strlen(match_message_lines[i]), 13.0f, fy, scale);
        y += step;
    }
    font_select(previous_font);
    return 0;
}
