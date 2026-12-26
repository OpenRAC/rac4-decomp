/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    s32 killer;
    s32 victim;
    s32 weapon;
    s32 frames_left;
    s32 delay_frames;
} KillFeedLine;
typedef struct {
    s32 slots[8];
} TowerIndices;
typedef struct {
    u8 pad0[0x20];
    KillFeedLine displaySlots[3];
    u8 pad5C[0x594 - 0x5C];
    u8 group1[10];
    u8 group2[10];
    u8 group3[10];
    u8 pad5B2[2];
    s32 slotWords[10];
    u8 pad5DC[0x65C - 0x5DC];
    TowerIndices *indices;
} TowerSlots;
extern s32 hud_hidden[];
extern TowerSlots match_stats;
extern s32 *hero_count_ptr;
extern s32 font_current;
extern s32 match_message_count;
extern s32 kill_feed_weapon_text_ids[];
extern char (*match_setup)[16];
extern char kill_feed_line_format[];
extern void font_select(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);
extern void font_draw_scaled(f32, f32, u64, const char *, s32, f32);


/* Draws the kill feed, up to three lines of killer, weapon text and victim, and restores the
   previous font. Draws fewer lines with split screen or other messages showing. */
s32 kill_feed_draw(void)
{
    char buf[0x200];
    s32 previous_font;
    s32 y;
    s32 step;
    f32 scale;
    s32 line_count;
    s32 message_count;
    s32 i;
    s32 killer;
    s32 victim;
    const char *weapon_text;
    f32 fy;
    s32 len;

    if (hud_hidden[0] != 0) {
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
    previous_font = font_current;
    if (*hero_count_ptr >= 2) {
        font_select(0);
    }
    line_count = 2;
    if (*hero_count_ptr <= line_count) {
        line_count = 3;
    }
    message_count = match_message_count;
    if (message_count != 0) {
        y += message_count * step;
        line_count -= message_count;
        if (line_count < 0) {
            line_count = 0;
        }
    }
    for (i = 0; i < line_count; i++) {
        if (match_stats.displaySlots[i].delay_frames > 0) {
            continue;
        }
        if (match_stats.displaySlots[i].frames_left == 0) {
            continue;
        }
        killer = match_stats.displaySlots[i].killer;
        victim = match_stats.displaySlots[i].victim;
        if (victim >= 0 && killer >= 0) {
            weapon_text = text_get(kill_feed_weapon_text_ids[match_stats.displaySlots[i].weapon]);
            libc_sprintf(buf, kill_feed_line_format, match_setup[killer], weapon_text, match_setup[victim]);
            fy = (f32)y;
            len = libc_strlen(buf);
            font_draw_scaled(13.0f, fy, (s32)0x90FFFFFF, buf, len, scale);
            y += step;
        }
    }
    font_select(previous_font);
    return 0;
}
