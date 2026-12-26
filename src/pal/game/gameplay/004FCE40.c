#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x2F24];
    f32 f2F24;
} Hero;

typedef struct {
    f32 drop_accumulator;
    u8 pad4[0x14];
    f32 drop_step_scale;
    u8 pad1C[0x8];
} DifficultyRecord;

extern s32 local_vehicle_suppresses_ammo_drops(void);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern Hero *hero_list[];
extern DifficultyRecord difficulty_scales[];
extern s32 game_difficulty;
extern s32 current_level;
extern s32 current_challenge_index;

/* Adds amount to an f32 accumulator; counts and subtracts steps of max f2F24 * rate * `rand_range`(1, 2). */
s32 func_004FCE40(s32 amount) {
    f32 max;
    f32 step;
    f32 v;
    f32 rate;
    s32 i;
    s32 count;
    Hero **p;
    Hero *x;

    if (local_vehicle_suppresses_ammo_drops() != 0) {
        return 0;
    }
    difficulty_scales[0].drop_accumulator += (f32)amount;
    max = 0.0f;
    p = hero_list;
    x = *p;
    for (i = 0; i < 10; i++) {
        if (x != NULL) {
            v = x->f2F24;
            if (0.0f < v && max < v) {
                max = v;
            }
        }
        p++;
        x = *p;
    }
    count = 0;
    rate = difficulty_scales[game_difficulty].drop_step_scale;
    step = max * rate * rand_range(1.0f, 2.0f);
    if (current_level == 15 && current_challenge_index == 3 && rand_below(4) == 0) {
        step = 0.0f;
    }
    while (step < difficulty_scales[0].drop_accumulator) {
        difficulty_scales[0].drop_accumulator -= step;
        count++;
        if (step <= 0.0f) {
            break;
        }
    }
    return count;
}
