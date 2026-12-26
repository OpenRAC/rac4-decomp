/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x40];
    u8 remove;
    u8 pad41[0x7];
    f32 drag;
    u8 pad4C[0x4];
    f32 loss;
    f32 half;
    u8 pad58[0x8];
    f32 damage;
    u8 pad64[0x4];
    s32 time;
    s32 kind;
    u8 pad70[0x10];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x3];
    Model *model;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q forward;
    vu0_q right;
    vu0_q up;
} Moby;

extern Moby *bubble_spawn(s32, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);
extern void bubble_set_up_axis(Moby *, vu0_q, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);

/* Sends the spent object off backwards, slows it down and picks its next state by its size. */
static __inline__ void launch(Moby *moby) {
    vu0_q back = vu0_const_x(0xBF800000);
    Vars *own = moby->vars;

    bubble_spawn(own->kind, moby->pos,
                      vu0_scale_here(vu0_scale_here(own->velocity, vu0_const_x(0x3CA3D70B)), back),
                      own->velocity, moby->scale / moby->model->size * 0.65f,
                      own->damage, own->time, 0x64);
    bubble_set_up_axis(moby, vu0_scale_here(own->velocity, back), 1);
    own->half = moby->scale * 0.5f;
    own->drag = 0.95f;
    if (own->half / moby->model->size < 0.85f) {
        func_00474368(moby, 5, -1);
    } else if (moby->state != 6) {
        func_00474368(moby, 6, -1);
    }
}

/* Scales the object by its drag, which sinks to 1, and then sends it off; below half its old size it picks a new rate. */
void bubble_grow_and_split(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->scale < vars->half) {
        vars->drag = rand_range_pal(1.0025f, 1.0032f);
        vars->loss = rand_range_pal(0.00001f, 0.000025f);
        moby->scale = vars->half;
    } else {
        moby->scale *= vars->drag;
        if (vars->drag > 1.0f) {
            vars->drag -= vars->loss;
            vars->drag = vars->drag < 1.0f ? 1.0f : vars->drag;
        }
        if (vars->drag == 1.0f) {
            launch(moby);
        }
    }
}
