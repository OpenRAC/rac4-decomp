#include "pal/l41_tower_slots.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 D_00245D90[];
extern s32 *hero_count_ptr;
extern s32 font_current;
extern s32 D_002235B8;
extern s32 D_00398418[];
extern char (*D_L00_0021E070)[16];
extern char D_002207E8[];
extern u8 game_settings[];

extern void font_select(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(char *);
extern void font_draw_string(f32, f32, f32, unsigned long, char *, s32, f32, s32, s32, unsigned long, f32, f32);
extern void font_draw_scaled_pal(f32, f32, unsigned long, char *, s32, f32);

s32 match_event_lines_draw(void)
{
    char buf[0x200];
    s32 old;
    s32 y;
    s32 step;
    f32 scale;
    s32 n;
    s32 k;
    s32 i;
    s32 a;
    s32 b;
    f32 zero;
    const char *str;
    f32 fy;
    s32 len;

    if (D_00245D90[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 0xF;
    switch (*hero_count_ptr) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 0xC;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        return 0;
    }
    old = font_current;
    if (*hero_count_ptr >= 2) {
        font_select(0);
    }
    n = 2;
    if (*hero_count_ptr <= n) {
        n = 3;
    }
    k = D_002235B8;
    if (k != 0) {
        y += k * step;
        n -= k;
        if (n < 0) {
            n = 0;
        }
    }
    zero = 0.0f;
    for (i = 0; i < n; i++) {
        if (match_player_stats.displaySlots[i].x10 > 0) {
            continue;
        }
        if (match_player_stats.displaySlots[i].xC == 0) {
            continue;
        }
        b = match_player_stats.displaySlots[i].x4;
        a = match_player_stats.displaySlots[i].x0;
        if (b >= 0 && a >= 0) {
            str = text_get(D_00398418[match_player_stats.displaySlots[i].x8]);
            libc_sprintf(buf, D_002207E8, D_L00_0021E070[a], str, D_L00_0021E070[b]);
            if (game_settings[0xB3] != 0) {
                fy = (f32)y;
                len = libc_strlen(buf);
                font_draw_string(13.0f, fy, scale * 0.75f, (s32)0x90FFFFFF, buf, len, scale, 0, 0, 0x80000000, 0.0f, 0.0f);
            } else {
                fy = (f32)y;
                len = libc_strlen(buf);
                font_draw_scaled_pal(13.0f, fy, (s32)0x90FFFFFF, buf, len, scale);
            }
            y += step;
        }
    }
    font_select(old);
    return 0;
}
