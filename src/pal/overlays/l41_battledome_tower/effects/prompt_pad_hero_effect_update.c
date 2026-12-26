#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Other Other;

typedef struct OtherVt {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Other *);
} OtherVt;

struct Other {
    u8 pad0[0x14];
    OtherVt *methods;
    u8 pad18[0xA0 - 0x18];
    u128 position;
    u8 padB0[0x266D - 0xB0];
    u8 x266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 player_index;
};

typedef struct Vars {
    u8 pad0[0x70];
    s32 timer[10];
    s32 target[10];
} Vars;

extern f32 pad_view_flash_fades;
extern s32 game_frame_count;
extern u8 *D_00222894;

extern void spark_spawn_falling(u128, f32);
extern void spark_spawn_rising(u128, f32);
extern void speck_spawn_orbiting(u128, f32);
extern s32 timer_tick_pal(s32 *);
extern s32 prompt_pad_effect_event_matches(u8 *, s32);
extern void prompt_pad_send_effect_event(u8 *, s32);

/* Per-hero effects of a pad moby: fades the hero's view value and, while the hero's timer runs,
   spawns rising or (for a negative timer) falling particles around him. When the timer ends it
   applies the pending follow-up for that hero. */
void prompt_pad_hero_effect_update(u8 *moby, Other *hero) {
    Vars *vars;
    s32 hero_index;
    s32 view_index;
    s32 falling;
    s32 i;
    s32 k;
    u8 *p;

    hero_index = hero->player_index;
    vars = *(Vars **)(moby + 0xAC);
    view_index = -1;
    if (hero->x266D != 0) {
        view_index = hero->methods->get_view_index(hero);
    }
    if (view_index != -1) {
        f32 *t = &(&pad_view_flash_fades)[view_index];
        if (*t > 0.0f) {
            *t -= 0.05f;
            if (*t < 0.0f) {
                *t = 0.0f;
            }
        }
    }
    if (vars->timer[hero_index] == 0) {
        return;
    }
    falling = 0;
    moby[0x30] = 0xFF;
    if (vars->timer[hero_index] < 0) {
        falling = 1;
        vars->timer[hero_index] = -vars->timer[hero_index];
    }
    if (game_frame_count % 10 == 0) {
        if (falling) {
            for (k = 99; k >= 0; k--) {
                spark_spawn_falling(hero->position, 1.0f);
            }
        } else {
            for (k = 99; k >= 0; k--) {
                spark_spawn_rising(hero->position, 1.0f);
            }
        }
    }
    for (i = 0; i < ((50 - vars->timer[hero_index]) / 8) * 0.5f; i++) {
        speck_spawn_orbiting(hero->position, 1.0f - (50.0f - vars->timer[hero_index]) / 50.0f * 0.75f);
    }
    if (timer_tick_pal(&vars->timer[hero_index]) != 0) {
        if (view_index != -1 && !falling) {
            f32 *t = &(&pad_view_flash_fades)[view_index];
            *t = 0.6f;
        }
        if (!falling && hero->x266D != 0 && vars->target[hero_index] != -1) {
            p = D_00222894 + (vars->target[hero_index] << 8);
            if (p != NULL && prompt_pad_effect_event_matches(p, hero_index) == 0) {
                prompt_pad_send_effect_event(p, hero_index);
            }
        }
        vars->target[hero_index] = -1;
    }
    if (falling && vars->timer[hero_index] == 0x2E && view_index != -1) {
        (&pad_view_flash_fades)[view_index] = 0.6f;
    }
    if (falling) {
        vars->timer[hero_index] = -vars->timer[hero_index];
    }
}
