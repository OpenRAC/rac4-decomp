/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 kind;
    f32 size_start;
} Vars;
extern f32 D_002222C8;
extern u8 *D_00276758[];
extern s32 rand_below(s32);
extern u8 *func_00490968(s32);
extern s32 func_001633D0(void);

/* Spawns a falling drop particle. */
u8 *func_L00_0060B928(vu0_q *position, vu0_q *velocity, s32 rgba, s32 rgba_end, f32 size, s32 life, s32 kind) {
    u8 *particle;
    Vars *vars;
    u8 *texture_entry;

    if (life == 0) {
        return 0;
    }
    if (0.9f < D_002222C8) {
        if (rand_below(3) == 0) {
            return 0;
        }
    }
    if (0.95f < D_002222C8) {
        if (rand_below(2) == 0) {
            return 0;
        }
    }
    if (1.0f < D_002222C8) {
        if (rand_below(1) == 0) {
            return 0;
        }
    }
    particle = func_00490968(16);
    if (particle != 0) {
        *(vu0_q *)(particle + 16) = *position;
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        *(f32 *)(particle + 12) = size;
        particle[9] = 68;
        particle[3] = 68;
        particle[8] = func_001633D0();
        texture_entry = D_00276758[0] + kind;
        if (kind == 3) {
            texture_entry = D_00276758[0];
        }
        vars = (Vars *)(particle + 32);
        particle[2] = *texture_entry;
        *(s16 *)(particle + 10) = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->kind = kind;
        vars->velocity = *velocity;
        vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(vu0_lane_z(*position) - 0.5f));
    }
    return particle;
}
