/* cflags: -fno-thread-jumps -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad0[4]; f32 scale; u8 pad8[0x1C]; } DamageRow;
typedef struct { u8 pad0[0x44]; f32 health; } HealthOut;
typedef struct { u8 pad0[4]; HealthOut *out; } Bar;
typedef struct {
    u8 pad0[0x408];
    s16 shield_timer;
    u8 pad40A[0x420 - 0x40A];
    s16 invulnerable_timer;
    u8 pad422[0x266D - 0x422];
    u8 is_local;
    u8 pad266E[0x2E20 - 0x266E];
    f32 health;
    u8 pad2E24[0x2E80 - 0x2E24];
    f32 lastHit;
    u8 pad2E84[0x2ED8 - 0x2E84];
    s32 flash;
    u8 pad2EDC[0x2F28 - 0x2EDC];
    Bar *bar;
    u8 pad2F2C[0x2FB4 - 0x2F2C];
    s32 level;
} Hero;

extern s32 game_difficulty[1];
extern s32 is_online_game[1];
extern DamageRow D_L01_003BD588[];
extern f32 hero_armor_damage_multipliers[];

static inline f32 level_scale(s32 level) {
    if (is_online_game[0] == 1) {
        return hero_armor_damage_multipliers[level];
    }
    return 1.0f;
}

/* Takes damage from the hero's health, scaled by the difficulty rows, and shows the new value. */
void hero_take_damage(Hero *hero, f32 amount) {
    s32 mode;

    if (!hero->is_local || hero->invulnerable_timer != 0 || amount <= 0.0f) return;
    hero->lastHit = amount;
    amount *= D_L01_003BD588[game_difficulty[0]].scale;
    mode = is_online_game[0];
    if (mode == 1 || hero->shield_timer != 0) {
        amount *= level_scale(hero->level);
    }
    hero->flash = 300;
    amount = (s32)(amount + 0.5f);
    amount = amount < 1.0f ? 1.0f : amount;
    hero->health -= amount;
    hero->health = hero->health < 0.0f ? 0.0f : hero->health;
    if (hero->bar && hero->bar->out) {
        hero->bar->out->health = hero->health;
    }
}
