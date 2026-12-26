/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj Obj;
typedef struct Type1 Type1;

typedef struct Vars {
    u8 pad00[0xE0];
    Obj *rings[3];
    u8 fEC;
    u8 fED;
    u8 hit_steps;
    u8 padEF[9];
    s16 current_ring;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    u128 f10;
    u8 pad20[0x8C];
    Vars *pvars;
} Moby;

extern PalEffectQuad zero_vector_l06;
extern void moby_break_into_pieces(Obj *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void moby_delete(Obj *obj);
extern s32 func_L00_0061FCC0(void);
extern void score_objective_add_double_points_time(Type1 *arg0);
extern int moby_damage_sphere(void *, float, u128, int, float, float, int, int, int);
extern void ring_target_update_scale(int a1);

/* Removes the current part, then frees the moby with an effect when none is left. */
void ring_target_break_ring(Moby *moby) {
    Vars *vars = moby->pvars;
    Obj *part;

    vars->hit_steps = 0;
    part = vars->rings[vars->current_ring];
    moby_break_into_pieces(part, -1, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
    moby_delete(part);
    vars->rings[vars->current_ring] = NULL;
    vars->current_ring--;
    if (vars->fEC == 2) {
        score_objective_add_double_points_time((Type1 *)func_L00_0061FCC0());
    } else if (vars->fEC == 1) {
        moby_damage_sphere(moby, 6.0f, moby->f10, 0x800, 1.0f, 1.0f, 0, 1, 0);
    }
    if (vars->current_ring < 0) {
        explosion_spawn(moby->f10, PAL_COLORED_EFFECT_ARGS(1.0f), zero_vector_l06);
        moby_delete((Obj *)moby);
    } else {
        ring_target_update_scale((s32)moby);
    }
}
