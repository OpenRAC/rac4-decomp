/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars {
    f32 t;
    f32 f4[2];
    f32 radius;
    u8 pad10[0x10];
    vu0_q target;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x47];
    u8 previous_state;
    u8 pad69[0x2F];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x21];
    vu0_q up_direction;
} Moby;

extern s32 D_00222618;
extern void func_00474368(Moby *, s32, s32);
extern void moby_delete_pal(Moby *);
extern void callback_list_append_pal(s32 *, void (*)(Moby *), Moby *);
extern void drop_beam_heal_nearby(Moby *);
extern void drop_beam_draw_charge(Moby *);
extern void drop_beam_draw_fall(Moby *);
extern void drop_beam_draw_landed(Moby *);
extern void drop_beam_draw_fade_out(Moby *);

static inline s32 first_time(Moby *moby) {
    s32 first;
    u8 flags = moby->flags;
    if ((flags ^ 1) & 1) {
        first = 1;
        moby->flags = flags | 1;
    } else {
        first = 0;
    }
    return first;
}

/* Runs a four-state cycle: charges for a second, drops the moby along its axis onto its target,
   holds, then fades and deletes it, queuing a light effect in each state. */
void drop_beam_update(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 1:
        if (first_time(moby)) {
            vars->t = 0.0f;
        }
        vars->t += 0.010000001f;
        if (vars->t > 1.0f) {
            vars->t = 1.0f;
            func_00474368(moby, 2, -1);
        }
        callback_list_append_pal(&D_00222618, drop_beam_draw_charge, moby);
        break;
    case 2:
        if (first_time(moby)) {
            vars->t = 0.0f;
        }
        vars->t += 0.040000003f;
        if (vars->t > 1.0f) {
            moby->position = vars->target;
            drop_beam_heal_nearby(moby);
            vars->t = 1.0f;
            func_00474368(moby, 3, -1);
        } else {
            vu0_q step = vu0_scale_xyz(moby->up_direction, vu0_float_x(vars->radius * 1.41f * (1.0f - vars->t)));
            moby->position = vu0_sub_xyz(vars->target, step);
        }
        callback_list_append_pal(&D_00222618, drop_beam_draw_fall, moby);
        break;
    case 3:
        if (first_time(moby)) {
            vars->t = 0.0f;
        }
        vars->t += 0.040000003f;
        if (vars->t > 1.0f) {
            vars->t = 1.0f;
            func_00474368(moby, 4, -1);
        }
        callback_list_append_pal(&D_00222618, drop_beam_draw_landed, moby);
        break;
    case 4:
        if (first_time(moby)) {
            vars->t = 0.0f;
            if (moby->previous_state == 1) {
                vars->t = 1.0f;
            }
            moby->collision = 0;
        }
        vars->t += 0.010000001f;
        if (vars->t > 1.0f) {
            moby_delete_pal(moby);
        } else {
            callback_list_append_pal(&D_00222618, drop_beam_draw_fade_out, moby);
        }
        break;
    }
}
