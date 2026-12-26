/* cflags: -O2 -G16 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x2FE];
    s16 airborne_frames;
    u8 pad300[0x370 - 0x300];
    s32 state_frames;
    u8 pad374[0x658 - 0x374];
    f32 anim_frame;
    u8 pad65C[0x1D0E - 0x65C];
    u8 jump_falling;
    u8 pad1D0F[0x23E0 - 0x1D0F];
    void *f23E0;
    u8 pad23E4[0x25CC - 0x23E4];
    s32 state;
} Player;

typedef struct {
    s32 transition_frames;
    s32 f4;
    void *pack_moby;
    s32 fC;
    u8 pad10[0x10];
    f32 cone_size;
    f32 f24;
    f32 f28;
    f32 glow_size;
    f32 cone_size_step;
    f32 f34;
    f32 f38;
    f32 f3C;
} ThrusterVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    ThrusterVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x1A0];
    s32 held_buttons;
} PadState;

extern struct {
    Player *p;
} D_0021EE38;
extern PadState *first_player_pad;
extern s32 D_0022131C;
typedef struct {
    s32 color;
    s32 f04;
    s16 f08;
    s16 f0A;
    u16 life;
} JetConfig;

/* The three kinds of sparks. */
JetConfig thruster_first_jet_puff_style = { 0xCFFF0000, 0xCF0000, -10, 40, 5 };
JetConfig thruster_second_jet_puff_style = { 0x6000FFFF, 0x80, -10, 40, 6 };
JetConfig thruster_third_jet_puff_style = { 0xEFFF7F4F, 0xFF0000, -20, 30, 4 };
extern s32 pad_button_remap_for_player(s32, s32);
extern s32 timer_tick_pal(void *);
extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern vu0_q vector_random_in_box(f32);
extern f32 rand_range_pal(f32, f32);
extern void particle_spawn_jet_puff(void *, vu0_q *, vu0_q *, void *, s32);
extern void thruster_smoke_emit(void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void thruster_flame_draw(void *);

/* A vector that goes to a function by address. */
typedef struct {
    vu0_q q;
} Vector;

/* Puts three points at random offsets around a place. blank is read before it is set, as on the disc: only
   its w is left. */
static __inline__ void scatter_ends(vu0_q *place, vu0_q *a, vu0_q *b, vu0_q *c, f32 range)
{
    vu0_q blank;

    blank = vu0_set_w(blank, vu0_w_bits(0));
    *a = blank;
    *b = blank;
    *c = blank;
    vector_random_in_box(range);
    *a = vector_random_in_box(range);
    *b = vector_random_in_box(range);
    *c = vector_random_in_box(range);
    *a = vu0_add_xyz(*place, *a);
    *b = vu0_add_xyz(*place, *b);
    *c = vu0_add_xyz(*place, *c);
}

/* Runs the thruster effect of the player's pack: decides from the player's state whether it is
   on, grows it, throws sparks and smoke while on, and fades it out. vel and blank are read
   before they are set, as on the disc. */
void thruster_effect_update(Moby *moby)
{
    ThrusterVars *vars = moby->pvars;
    s32 thrusting = 0;
    vu0_q pos;
    vu0_q end0;
    vu0_q end1;
    vu0_q end2;
    Vector vel;
    void *target;
    vu0_q zw, zy;
    f32 kick;
    f32 drag;
    f32 spread;

    if (moby->state == 1 || moby->state == 3) {
        Player *player = D_0021EE38.p;

        if ((u32)(player->state - 0xB) < 4 ||
            (player->state == 0x1B && player->anim_frame >= 6.0f && player->anim_frame <= 16.0f)) {
            if (!D_0021EE38.p->jump_falling) {
                thrusting = 1;
            }
        }
        if (D_0021EE38.p->state == 0x84 && (first_player_pad->held_buttons & pad_button_remap_for_player(0x40, 0))) {
            thrusting = 1;
        }
        if (D_0021EE38.p->state == 0x10) {
            if (D_0021EE38.p->state_frames < 0x25) {
                thrusting = 1;
            }
        }
        if (D_0021EE38.p->state == 0x21) {
            if (D_0021EE38.p->state_frames < 0xC || (D_0021EE38.p->state_frames >= 0x1C && D_0021EE38.p->airborne_frames != 0)) {
                thrusting = 1;
            }
        }
        if (D_0021EE38.p->state == 8) {
            thrusting = 1;
        }
        if (D_0021EE38.p->state == 0x84) {
            thrusting = 1;
        }
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->f30 = 0xFF;
        moby->position = vu0_add_z(moby->position, vu0_const_x(0x3F000000));
        moby->mode_flags |= 1;
        break;
    case 1:
        if (thrusting) {
            moby->state = 2;
            vars->transition_frames = 2;
            vars->cone_size_step = 0.00625f;
            vars->f34 = 0.1f;
            vars->f38 = 0.025f;
            vars->f3C = 0.0125f;
            vars->cone_size = 0.0f;
            vars->f24 = 0.0f;
            vars->f28 = 0.0f;
            vars->glow_size = 0.0f;
        }
        break;
    case 2:
        vars->cone_size += vars->cone_size_step;
        vars->f24 += vars->f34;
        vars->f28 += vars->f38;
        vars->glow_size += vars->f3C;
        vars->pack_moby = D_0021EE38.p->f23E0;
        if (timer_tick_pal(vars)) {
            moby->state = 3;
            vars->cone_size = 0.0125f;
            vars->f24 = 0.2f;
            vars->f28 = 0.05f;
            vars->fC = 0;
            vars->glow_size = 0.025f;
        }
        break;
    case 3:
        vars->pack_moby = target = D_0021EE38.p->f23E0;
        drag = 0.1f;
        zy = vu0_const_x(0);
        zw = vu0_w_bits(0);
        vel.q = vu0_set_x(vel.q, vu0_const_x(0));
        vel.q = vu0_set_y(vel.q, zy);
        vel.q = vu0_set_w(vel.q, zw);
        vel.q = vu0_set_z(vel.q, vu0_const_x(0));
        if (vars->f4) {
            moby_joint_world_position_pal(target, 1, &pos);
        } else {
            moby_joint_world_position_pal(target, 3, &pos);
        }
        spread = 0.025f;
        scatter_ends(&pos, &end0, &end1, &end2, spread);
        kick = -(rand_range_pal(30.0f, 40.0f) * 0.020000001f) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end0, &vel.q, &thruster_first_jet_puff_style, 1);
        kick = -(rand_range_pal(30.0f, 40.0f) * 0.020000001f) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end1, &vel.q, &thruster_second_jet_puff_style, 1);
        kick = -(rand_range_pal(30.0f, 40.0f) * 0.020000001f) * drag;
        vel.q = vu0_set_z(vel.q, vu0_float_x(kick));
        particle_spawn_jet_puff(moby, &end2, &vel.q, &thruster_third_jet_puff_style, 1);
        if (!thrusting) {
            moby->state = 4;
            vars->transition_frames = 7;
            vars->cone_size_step = 0.0125f / 7.0f;
            vars->f34 = 0.2f / 7.0f;
            vars->f38 = 0.05f / 7.0f;
            vars->f3C = 0.025f / 7.0f;
        } else {
            vars->cone_size = 0.0125f;
            thruster_smoke_emit(moby);
        }
        break;
    case 4:
        if (timer_tick_pal(vars)) {
            moby->state = 1;
        } else {
            vars->cone_size -= vars->cone_size_step;
            vars->f24 -= vars->f34;
            vars->f28 -= vars->f38;
            vars->glow_size -= vars->f3C;
            vars->pack_moby = D_0021EE38.p->f23E0;
            callback_list_append_pal(&D_0022131C, thruster_flame_draw, moby);
        }
        break;
    }
}
