/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x320];
    Moby *target;
    u8 pad324[0x4D0 - 0x324];
    vu0_q from;
    vu0_q to;
    u8 pad4F0[0x12];
    u8 swung;
    u8 pad503;
    u8 hit;
} Vars;
struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
};
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x14];
} Contact;

extern Contact trace_result;
extern s32 moby_line_attack(Moby *, vu0_q *, vu0_q *, s32, f32, f32, s32, s32, s32);

/* Hits what lies along a blade, in four steps between its last place and the new one, and keeps the new place. */
void jumping_bot_sweep_blade_hit(Moby *moby, vu0_q from, vu0_q to, f32 damage) {
    Vars *vars = moby->vars;

    if (vars->swung) {
        s32 i;
        for (i = 0; i < 4.0f; i++) {
            vu0_q ends[2];
            f32 t = i * 0.25f;
            vu0_q before = vu0_float_x(t);
            vu0_q now = vu0_float_x(1.0f - t);
            ends[0] = vu0_add_xyz(vu0_scale_xyz(from, now), vu0_scale_xyz(vars->from, before));
            ends[1] = vu0_add_xyz(vu0_scale_xyz(to, now), vu0_scale_xyz(vars->to, before));

            moby_line_attack(moby, &ends[0], &ends[1], 0x801, damage, 1.0f, 0, 1, 0);
            if (trace_result.moby == vars->target) {
                vars->hit = 1;
            }
        }
    } else {
        moby_line_attack(moby, &from, &to, 0x801, damage, 1.0f, 0, 1, 0);
        if (trace_result.moby == vars->target) {
            vars->hit = 1;
        }
    }
    vars->from = from;
    vars->to = to;
    vars->swung = 1;
}
