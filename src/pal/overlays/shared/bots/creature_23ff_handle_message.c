/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class492430;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x80];
    f32 f1C0;
    f32 f1C4;
    u8 pad1C8[0x2D4];
    f32 f49C;
    u8 pad4A0[0x30];
    vu0_q f4D0;
} Vars492430;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class492430 *f24;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    Vars492430 *pvars;
    u8 padB0[0x40];
    vu0_q rotation;
    u8 pad100[0];
} Moby492430;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        s32 i;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } fC;
    vu0_q destination;
} Msg492430;

typedef struct {
    vu0_q q;
    f32 f10, f14;
} Msg4;

void creature_23ff_activate(Moby492430 *);
void moby_launch_forward(Moby492430 *, f32, f32);
void moby_jump_to(Moby492430 *, f32, vu0_q);
void creature_23ff_appear_action(void);
extern u8 D_221280[];
extern s32 moby_start_action_pal(Moby492430 *, s32, void (*)(void), s32, s32, s32, f32);
extern s32 spawn_effect_class_dispatch(void *, void *, void *, void *, void *, s32, s32);
extern void func_00474368(Moby492430 *, s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);

// Handles the messages sent to this object.
void creature_23ff_handle_message(Moby492430 *moby, s32 msg, Msg492430 *data) {
    Vars492430 *vars = moby->pvars;

    switch (msg) {
    case 0:
        creature_23ff_activate(moby);
        moby_launch_forward(moby, data->f0 * 0.020000001f, data->f4 * 0.020000001f);
        moby_start_action_pal(moby, 7, creature_23ff_appear_action, 0, 0, 0, 0.0f);
        vars->f13C = data->fC.i;
        break;
    case 1:
        creature_23ff_activate(moby);
        if (data->fC.b.b1) {
            moby_jump_to(moby, data->f8 + vec_z(data->destination) - vu0_lane_z(moby->pos), data->destination);
        } else {
            moby_launch_forward(moby, data->f0 * 0.020000001f, data->f4 * 0.020000001f);
        }
        moby_start_action_pal(moby, 7, creature_23ff_appear_action, 0, 0, 0, 0.0f);
        if (data->fC.b.b0) {
            spawn_effect_class_dispatch(D_221280, moby, &moby->pos, &moby->rotation, 0, 0, 0);
        }
        break;
    case 3: {
        f32 lo;
        f32 hi;
        vu0_q old;
        vu0_q raw;
        f32 angle;

        creature_23ff_activate(moby);
        lo = -1.0f;
        hi = 1.0f;
        old = moby->pos;
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 ry = rand_range_pal(lo, hi);
            moby->pos = vu0_add_y(moby->pos, vu0_float_x(ry));
        }
        {
            f32 r = rand_range_pal(lo, hi);
            raw = vu0_add_x(moby->pos, vu0_float_x(r));
            moby->pos = raw;
            angle = math_atan2_pal(vec_x(raw) - vec_x(old), vec_y(raw) - vec_y(old));
        }
        ((f32 *)&moby->rotation)[2] = angle;
        vars->f1C4 = vars->f1C0 = angle;
        moby_launch_forward(moby, 0.120000005f, 0.120000005f);
        moby_start_action_pal(moby, 7, creature_23ff_appear_action, 0, 0, 0, 0.0f);
        break;
    }
    case 2:
        creature_23ff_activate(moby);
        vars->f4D0 = *(vu0_q *)data;
        vars->f49C = ((Msg4 *)data)->f10;
        func_00474368(moby, 7, -1);
        break;
    case 4:
        creature_23ff_activate(moby);
        moby->scale = moby->f24->scale * ((Msg4 *)data)->f14;
        moby_jump_to(moby, ((Msg4 *)data)->f10, ((Msg4 *)data)->q);
        moby_start_action_pal(moby, 7, creature_23ff_appear_action, 0, 0, 0, 0.0f);
        break;
    }
}
