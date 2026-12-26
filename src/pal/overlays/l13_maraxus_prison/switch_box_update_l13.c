/* cflags: -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

typedef struct {
    s32 place;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 frames;
    u8 pad18[4];
    f32 f1C;
    f32 turn;
    u8 pad24[0x33 - 0x24];
    u8 done;
    u8 pad34[0xC];
    s32 life;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x69 - 0x28];
    u8 state_type;
    u8 pad6A[4];
    s16 sound;
    u8 pad70[0x98 - 0x70];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 marks;
} Moby;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Place;

extern Place *level_cuboids;
extern vu0_q D_0022CF80[];
extern s32 switch_box_draw_callbacks;
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern f32 angle_add_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern void sound_stop_moby_voices(Moby *, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void message_cancel_pal(s32, s32);
extern s32 moby_group_all_done(s32);
extern void func_L08_00676060(s32);
extern void func_L08_00676190(s32);
extern void switch_draw_scrolling_quads_l13(Moby *);
extern s32 switch_box_init(Moby *, Vars *);
extern void switch_box_draw(Moby *);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->marks ^ 1) & 1) {
        moby->marks |= 1;
        return 1;
    }
    return 0;
}

static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(a, b));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A force field: it fades in and out, hums while it is up, and drops for good when its switch is done. */
void switch_box_update_l13(Moby *moby) {
    Vars *vars = moby->vars;
    f32 facing;

    if (switch_box_init(moby, vars) != 0) {
        return;
    }
    if (moby->state_type == 0) {
        return;
    }
    if (moby->state != 1) {
        vu0_q offset = vu0_sub_xyz(level_cuboids[vars->place].rows[3], D_0022CF80[0]);

        if (square_length(offset) < 2304.0f) {
            facing = dot_xy(D_0022CF80[2], offset);
        }
    }
    switch (moby->state) {
    case 1:
        if (entered(moby)) {
            moby->marks |= 4;
            sound_stop_moby_voices(moby, 1);
            sound_play_moby_pal(2, 0, moby);
            moby->collision = 0;
        }
        vars->frames = 0;
        vars->f1C = vars->f1C - 0.120000005f > 0.0f ? vars->f1C - 0.120000005f : 0.0f;
        if ((moby->marks & 4) == 0) {
            vars->done = 0;
        }
        if (vars->done == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (entered(moby)) {
            moby->sound = -1;
            moby->marks &= 0xFB;
            moby->collision = moby->class->collision;
        }
        if (moby->sound != -1 && sound_is_playing_on_moby_pal(moby, moby->sound) == 0) {
            moby->sound = -1;
        }
        if (moby->sound == -1) {
            moby->sound = sound_play_moby_pal(1, 4, moby);
        }
        vars->f1C = vars->f1C + 0.060000002f < 1.0f ? vars->f1C + 0.060000002f : 1.0f;
        vars->frames = vars->life;
        if (moby_group_all_done(vars->f8) != 0 || (moby->marks & 4)) {
            message_cancel_pal(0x2869, 1);
            message_cancel_pal(0x286E, 1);
            message_cancel_pal(0x286F, 1);
            message_cancel_pal(0x2881, 1);
            message_cancel_pal(0x32F8, 1);
            vars->done = 1;
            func_L08_00676060(vars->fC);
            func_L08_00676190(vars->f10);
        }
        if (vars->done != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            sound_play_moby_pal(0, 0, moby);
        }
        vars->f1C = 0.0f;
        if (++vars->frames >= vars->life) {
            func_00474368(moby, 2, -1);
        }
        if (vars->done != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    vars->turn = angle_add_pal(vars->turn, 0.0010471976f);
    if (vars->f1C > 0.0f) {
        callback_list_append_pal(&switch_box_draw_callbacks, switch_box_draw, moby);
        callback_list_append_pal(&switch_box_draw_callbacks, switch_draw_scrolling_quads_l13, moby);
    }
}
