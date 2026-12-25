#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Other Other;

typedef struct OtherVt {
    u8 pad0[0x4C];
    s32 (*x4C)(Other *);
} OtherVt;

struct Other {
    u8 pad0[0x14];
    OtherVt *x14;
    u8 pad18[0xA0 - 0x18];
    u128 xA0;
    u8 padB0[0x266D - 0xB0];
    u8 x266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 x2F10;
};

typedef struct Vars {
    u8 pad0[0x70];
    s32 timer[10];
    s32 target[10];
} Vars;

extern f32 D_002224E0;
extern s32 game_frame_count;
extern u8 *moby_array_start;

extern void func_L01_003DA310(u128, f32);
extern void func_L01_003DA480(u128, f32);
extern void func_L01_003DA5D8(u128, f32);
extern s32 timer_tick(s32 *);
extern s32 func_L41_003DF570(u8 *, s32);
extern void func_L41_003DF528(u8 *, s32);

/* Per-hero effects of a pad moby: fades the hero's view value and, while the hero's timer runs,
   spawns rising or (for a negative timer) falling particles around him. When the timer ends it
   applies the pending follow-up for that hero. */
void func_L41_003DEA10(u8 *moby, Other *hero) {
    Vars *vars;
    s32 hero_index;
    s32 view_index;
    s32 falling;
    s32 i;
    s32 k;
    u8 *p;

    hero_index = hero->x2F10;
    vars = *(Vars **)(moby + 0xAC);
    view_index = -1;
    if (hero->x266D != 0) {
        view_index = hero->x14->x4C(hero);
    }
    if (view_index != -1) {
        f32 *t = &(&D_002224E0)[view_index];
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
                func_L01_003DA310(hero->xA0, 1.0f);
            }
        } else {
            for (k = 99; k >= 0; k--) {
                func_L01_003DA480(hero->xA0, 1.0f);
            }
        }
    }
    for (i = 0; i < ((60 - vars->timer[hero_index]) / 8) * 0.5f; i++) {
        func_L01_003DA5D8(hero->xA0, 1.0f - (60.0f - vars->timer[hero_index]) / 60.0f * 0.75f);
    }
    if (timer_tick(&vars->timer[hero_index]) != 0) {
        if (view_index != -1 && !falling) {
            f32 *t = &(&D_002224E0)[view_index];
            *t = 0.6f;
        }
        if (!falling && hero->x266D != 0 && vars->target[hero_index] != -1) {
            p = moby_array_start + (vars->target[hero_index] << 8);
            if (p != NULL && func_L41_003DF570(p, hero_index) == 0) {
                func_L41_003DF528(p, hero_index);
            }
        }
        vars->target[hero_index] = -1;
    }
    if (falling && vars->timer[hero_index] == 0x37 && view_index != -1) {
        (&D_002224E0)[view_index] = 0.6f;
    }
    if (falling) {
        vars->timer[hero_index] = -vars->timer[hero_index];
    }
}
