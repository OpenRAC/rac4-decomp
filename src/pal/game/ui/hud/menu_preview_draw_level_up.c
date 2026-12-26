/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[8];
    s16 weapon;
    s16 level;
} State;

typedef struct {
    u8 pad0[8];
    s16 name;
} Item;

typedef struct {
    u8 pad0[0x20];
    s16 name;
} Upgrade;

typedef struct {
    u8 pad00[0xBD];
    u8 language;
} Options;

extern State menu_preview;
extern Options game_settings;
extern char level_up_number_format[];
s32 level_up_score_phase = 0;
s32 D_00220960 = 0x4D2;
s32 D_00220964 = 0x11D7;
s32 level_up_score_frames = 0;

extern void font_draw_string(f32, f32, unsigned long, const char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 hud_draw_rolling_digit(s32, s32, s32, u8, s32);
extern const char *text_get(s32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 weapon_get_level_mod(s32, s32);
extern Upgrade *alpha_mod_def_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);

/* Whether the text language is one of the numbers 2 to 5: for them the upgrade's name stands lower. */
static __inline__ s32 is_long(u8 language) {
    return language >= 2 && language <= 5;
}

/* Draws the weapon level-up screen: the weapon's name and level, its next upgrade and the XP total counting up. */
void menu_preview_draw_level_up(void) {
    char number[16];
    char score[0x10];
    Item *item;
    const char *name;
    s32 length;
    s32 scoreLength;
    s32 weapon = menu_preview.weapon;
    s32 level;
    s32 x;
    f32 left = 460.0f;
    f32 t;

    item = func_0054A290__pal(weapon, 0);
    level = menu_preview.level;
    libc_sprintf(number, level_up_number_format, level + 2);
    length = libc_strlen(number);
    if (length >= 2) {
        left = 445.0f;
    }
    font_draw_string(left, 110.0f, 0x78FFFFFF, text_get(0x2F20), -1, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    font_draw_string(500.0f, 110.0f, 0x78FFFFFF, number, length, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    font_draw_string(500.0f, 90.0f, 0x784078FF, text_get(item->name), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    if (level < 9) {
        f32 y = 389.0f;

        if (is_long(game_settings.language)) {
            y = 415.0f;
        }
        name = text_get(alpha_mod_def_get(weapon_get_level_mod(weapon, level + 1))->name);
        font_draw_string(420.0f, y, 0x78FFFFFF, name, -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
        font_draw_string(380.0f, 355.0f, 0x784078FF, text_get(0x2558), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    libc_sprintf(score, level_up_number_format, D_00220960);
    scoreLength = libc_strlen(score);
    if (level_up_score_phase == 0) {
        font_draw_string(170.0f, 350.0f, 0x78787878, score, scoreLength, 2.0f, 2.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (level_up_score_frames == 20) {
            level_up_score_frames = 0;
            level_up_score_phase = 1;
        } else {
            level_up_score_frames++;
        }
    } else if (level_up_score_phase == 1) {
        t = level_up_score_frames / 30.0f;
        font_draw_string(170.0f, t * 50.0f + 350.0f, ((s32)((1.0f - t) * 100.0f + 80.0f) << 24) | 0x787878, score, scoreLength,
                      2.0f - t * 0.5f, 2.0f - t * 0.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (level_up_score_frames == 30) {
            level_up_score_frames = 0;
            level_up_score_phase = 2;
        } else {
            level_up_score_frames++;
        }
    } else {
        x = 100;
        if (D_00220964 / 10000 > 0) {
            hud_draw_rolling_digit(0, 170, 340, D_00220964 / 10000 + '0', 5);
            x = 120;
        }
        if (D_00220964 / 1000 > 0) {
            hud_draw_rolling_digit(1, x + 70, 340, D_00220964 % 10000 / 1000 + '0', 4);
            x += 20;
        }
        if (D_00220964 / 100 > 0) {
            hud_draw_rolling_digit(2, x + 70, 340, D_00220964 % 1000 / 100 + '0', 3);
            x += 20;
        }
        hud_draw_rolling_digit(3, x + 70, 340, D_00220964 % 100 / 10 + '0', 2);
        hud_draw_rolling_digit(4, x + 90, 340, D_00220964 % 10 + '0', 1);
        font_draw_string(170.0f, 387.0f, 0x78787878, score, scoreLength, 1.5f, 1.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    if (weapon == 8) {
        name = text_get(0x34B2);
    } else {
        name = text_get(0x1604);
    }
    font_draw_string(85.0f, 355.0f, 0x784078FF, name, -1, 1.3f, 1.3f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
}
