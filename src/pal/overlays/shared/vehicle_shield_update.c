/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} Kind;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Kind *class_data;
    u8 pad28[0x60 - 0x28];
    s32 tint_color;
    u8 pad64[3];
    u8 f67;
    u8 previous_state;
    u8 pad69[0x98 - 0x69];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad000[0x270];
    vu0_q spawn_position;
    u8 pad280[0x2B0 - 0x280];
    Moby *moby;
    u8 pad2B4[0x2D0 - 0x2B4];
    s32 respawn_timer;
    u8 pad2D4[0x330 - 0x2D4];
    s32 spawn_effect;
} Vehicle;

struct Vars {
    Vehicle *f0;
    Moby *f4;
    f32 f8;
    u8 padC[0x14 - 0xC];
    f32 f14;
    u8 pad18[4];
    s32 f1C;
    vu0_q f20;
};

typedef struct {
    s32 f0;
} Word;

extern Word multiplayer_match_mode;
extern s32 D_00221318;
extern Moby *sphere_hit_mobys[];

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_delete_pal(Moby *);
extern void *class_vtable_get_pal(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_0053E038(Moby *);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern s32 moby_has_collision(Moby *);
extern void lamp_draw_callback_disc(Moby *);
extern void lamp_draw_callback_cone_start(Moby *);
extern void lamp_draw_callback_cone_end(Moby *);
extern void lamp_draw_callback_disc_inverse(Moby *);

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs an object that a vehicle lays down, by its state: it brightens up until something is near, rises into place,
 * waits, and fades out again. Another object shows its colour. */
void vehicle_shield_update(Moby *moby) {
    Vars *vars = moby->pvars;
    s32 count, i;

    if (vars->f0 != 0 && vars->f0->moby->f67 == 8) {
        vars->f0->spawn_effect = 0;
        vars->f0 = 0;
    }
    switch (moby->state) {
    case 1:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
        }
        if (vars->f0 == 0) {
            func_00474368(moby, 4, -1);
        } else {
            vars->f8 += 0.010000001f;
            if (vars->f8 > 1.0f) {
                vars->f8 = 1.0f;
                if (multiplayer_match_mode.f0 == 1) {
                    count = coll_test_sphere(&vars->f0->spawn_position, vars->f14 + 0.5f, 1, vars->f4, 0);
                } else {
                    count = coll_test_sphere(&vars->f0->spawn_position, vars->f14, 1, vars->f4, 0);
                }
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        if (func_0053E038(sphere_hit_mobys[i])) {
                            break;
                        }
                        if (sphere_hit_mobys[i]->class_id == 0x2039 || sphere_hit_mobys[i]->class_id == 0x205E ||
                            sphere_hit_mobys[i]->class_id == 0x2722 || sphere_hit_mobys[i]->class_id == 0x2737) {
                            break;
                        }
                        if (moby_has_collision(sphere_hit_mobys[i]) && !class_vtable_get_pal(sphere_hit_mobys[i]->class_id, 7, 0xC) &&
                            (sphere_hit_mobys[i]->class_data == 0 ||
                             (sphere_hit_mobys[i]->class_data->f46 != 0 && sphere_hit_mobys[i]->class_data->f46 != 0x16))) {
                            break;
                        }
                    }
                    if (i == count) {
                        count = 0;
                    }
                }
                if (count != 0) {
                    vars->f0->respawn_timer = 0xC8;
                } else {
                    func_00474368(moby, 2, -1);
                }
            }
        }
        if (vars->f8 < 1.0f) {
            vars->f4->tint_color = color_mix_pal(vars->f4->tint_color, vars->f1C, vars->f8);
        } else {
            vars->f4->tint_color = vars->f1C;
        }
        callback_list_append_pal(&D_00221318, lamp_draw_callback_disc, moby);
        break;
    case 2:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
        }
        vars->f8 += 0.040000003f;
        if (vars->f8 > 1.0f) {
            moby->position = vars->f20;
            vars->f8 = 1.0f;
            func_00474368(moby, 3, -1);
        } else {
            moby->position = vu0_sub_xyz(vars->f20, vu0_scale_xyz(moby->up_direction, vu0_float_x(vars->f14 * 1.41f * (1.0f - vars->f8))));
        }
        vars->f4->tint_color = vars->f1C;
        callback_list_append_pal(&D_00221318, lamp_draw_callback_cone_start, moby);
        break;
    case 3:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
            if (vars->f0 != 0) {
                vars->f0->respawn_timer = 1;
            }
        }
        vars->f8 += 0.040000003f;
        if (vars->f8 > 1.0f) {
            vars->f8 = 1.0f;
            func_00474368(moby, 4, -1);
        }
        vars->f4->tint_color = vars->f1C;
        callback_list_append_pal(&D_00221318, lamp_draw_callback_cone_end, moby);
        break;
    case 4:
        if (enter_state(moby)) {
            vars->f8 = 0.0f;
            if (vars->f0 != 0) {
                vars->f0->spawn_effect = 0;
            } else if (moby->previous_state == 1) {
                vars->f8 = 1.0f;
            }
            moby->collision = 0;
        }
        vars->f8 += 0.010000001f;
        if (vars->f8 > 1.0f) {
            moby_delete_pal(moby);
        } else {
            vars->f4->tint_color = color_mix_pal(vars->f1C, vars->f4->tint_color, vars->f8);
            callback_list_append_pal(&D_00221318, lamp_draw_callback_disc_inverse, moby);
        }
        break;
    }
}
