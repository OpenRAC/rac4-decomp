/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct {
    s32 x0;
    s32 x4;
    s32 text_index;
    s32 xC;
    s32 frames_left;
} TowerDisplaySlot;
typedef struct {
    s32 slots[8];
} TowerIndices;
typedef struct {
    u8 pad0[0x20];
    TowerDisplaySlot displaySlots[3];
    u8 pad5C[0x594 - 0x5C];
    u8 group1[10];
    u8 group2[10];
    u8 group3[10];
    u8 pad5B2[2];
    s32 slotWords[10];
    u8 pad5DC[0x65C - 0x5DC];
    TowerIndices *indices;
} TowerSlots;
extern s32 D_00245C90[];
extern TowerSlots match_player_stats_l41;
extern s32 *hero_count_ptr;
extern s32 font_current;
extern s32 D_002234B8;
extern s32 match_event_line_text_ids[];
extern char (*match_setup)[16];
extern char match_event_line_format[];
extern void font_select(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);
extern void font_draw_scaled(f32, f32, u64, const char *, s32, f32);


/* Draw the active display slots below the current lines and restore the previous font. */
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
    const char *str;
    f32 fy;
    s32 len;

    if (D_00245C90[0] != 0) {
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
    k = D_002234B8;
    if (k != 0) {
        y += k * step;
        n -= k;
        if (n < 0) {
            n = 0;
        }
    }
    for (i = 0; i < n; i++) {
        if (match_player_stats_l41.displaySlots[i].frames_left > 0) {
            continue;
        }
        if (match_player_stats_l41.displaySlots[i].xC == 0) {
            continue;
        }
        a = match_player_stats_l41.displaySlots[i].x0;
        b = match_player_stats_l41.displaySlots[i].x4;
        if (b >= 0 && a >= 0) {
            str = text_get(match_event_line_text_ids[match_player_stats_l41.displaySlots[i].text_index]);
            libc_sprintf(buf, match_event_line_format, match_setup[a], str, match_setup[b]);
            fy = (f32)y;
            len = libc_strlen(buf);
            font_draw_scaled(13.0f, fy, (s32)0x90FFFFFF, buf, len, scale);
            y += step;
        }
    }
    font_select(old);
    return 0;
}
