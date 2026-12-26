#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 interval_seconds;
    s32 f4;
    s32 is_active;
    s32 fC;
} HeroEventTimer;

typedef struct {
    u8 pad0[0x3CA];
    s16 idle_event_cooldown;
    u8 pad3CC[0x648 - 0x3CC];
    s32 anim_flags;
    u8 pad64C[0x2318 - 0x64C];
    s32 weapon_id;
    u8 pad231C[0x265A - 0x231C];
    u8 is_firing;
    u8 pad265B[0x2D7C - 0x265B];
    HeroEventTimer f2D7C[4];
} Hero;

extern f32 rand_range_pal(f32 a0, f32 a1);
extern s32 hero_is_health_low_pal(Hero *p);
extern s32 is_online_game;

/* At random picks one of four timed events that are ready, each with a chance per frame of 1
   over its interval in frames, and writes its index to out. With low health outside multiplayer
   it instead picks index 3 a third of the time. Returns 1 when an event was picked. */
s32 hero_roll_random_event(Hero *hero, s32 *event_index)
{
    s32 ready[20];
    s32 ready_count;
    s32 i;
    f32 chance;
    f32 roll;

    ready_count = 0;
    if (hero->idle_event_cooldown != 0) {
        return 0;
    }
    if (hero->is_firing != 0) {
        return 0;
    }
    if (hero->weapon_id == 2) {
        return 0;
    }
    if (is_online_game != 1) {
        if (hero_is_health_low_pal(hero) != 0) {
            *event_index = 3;
            if (hero->f2D7C[3].is_active != 0) {
                return 0;
            }
            if (!(hero->anim_flags & 2)) {
                return 0;
            }
            return rand_range_pal(0.0f, 1.0f) < 0.33f;
        }
    }
    for (i = 0; i < 4; i++) {
        if (hero->f2D7C[i].is_active == 0 && hero->f2D7C[i].interval_seconds != 0.0f && (i != 2 && i != 3)) {
            ready[ready_count++] = i;
        }
    }
    if (ready_count == 0) {
        return 0;
    }
    chance = 0.0f;
    for (i = 0; i < ready_count; i++) {
        chance += 1.0f / (f32)(s32)(hero->f2D7C[ready[i]].interval_seconds * 50.0f);
    }
    roll = rand_range_pal(0.0f, 1.0f);
    if (roll < chance) {
        for (i = 0; i < ready_count; i++) {
            *event_index = ready[i];
            chance -= 1.0f / (f32)(s32)(hero->f2D7C[ready[i]].interval_seconds * 50.0f);
            if (chance < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
