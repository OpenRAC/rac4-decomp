/* cflags: -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_13.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} MobyClass;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    MobyClass *moby_class;
    u8 pad28[0x41];
    u8 f69;
    u8 pad6A[4];
    s16 sound_handle;
    u8 pad70[0x28];
    s32 collision;
    u8 pad9C[0x10];
    struct SwitchVars *vars;
    u8 padB0[0xE];
    u8 fBE;
} SwitchMoby;

typedef struct SwitchVars {
    s32 cuboid_index;
    u8 pad4[4];
    s32 wait_group;
    s32 late_handler_group;
    s32 early_handler_group;
    s32 state_frames;
    u8 pad18[4];
    f32 f1C;
    f32 spin_angle;
    u8 pad24[0xF];
    u8 is_on;
    u8 pad34[0xC];
    s32 hold_frames;
} SwitchVars;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    vu0_q f20;
} Camera;

extern Camera D_0022CF00;
extern Cuboid *level_cuboids;
extern s32 switch_box_draw_callbacks[2];

extern s32 switch_box_init(SwitchMoby *, SwitchVars *);
extern void sound_stop_moby_voices(void *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_is_playing_on_moby(void *, s16);
extern s32 moby_group_all_done(s32);
extern void message_cancel(s32, s32);
extern void func_L08_00670FB8(s32);
extern void func_L08_006710E8(s32);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void callback_list_append(void *, void (*)(void), void *);
extern void switch_box_draw(void);
extern void switch_draw_scrolling_quads_l13(void);

/* The squared length of a vector. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The dot product of x and y; it only stays in the stack slot, as on the disc. */
static __inline__ void dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
}

/* Marks a new state as entered; whether it was new. */
static __inline__ s32 enter_state(SwitchMoby *p) {
    s32 r = (p->fBE ^ 1) & 1;
    if (r != 0) {
        p->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs a switch's state machine: it rises and falls with its timer, plays its sounds and draws while it moves. */
void switch_box_update_l13(SwitchMoby *moby) {
    SwitchVars *data = moby->vars;
    vu0_q offset;

    if (switch_box_init(moby, data)) {
        return;
    }
    if (!moby->f69) {
        return;
    }
    if (moby->state != 1) {
        offset = vu0_sub_xyz(level_cuboids[data->cuboid_index].pos, D_0022CF00.pos);
        if (length_squared(offset) < 2304.0f) {
            dot_xy(D_0022CF00.f20, offset);
        }
    }
    switch (moby->state) {
    case 1:
        if (enter_state(moby)) {
            moby->fBE |= 4;
            sound_stop_moby_voices(moby, 1);
            sound_play_moby(2, 0, moby);
            moby->collision = 0;
        }
        data->state_frames = 0;
        data->f1C = fmax_asm(data->f1C - 0.1f, 0.0f);
        if (!(moby->fBE & 4)) {
            data->is_on = 0;
        }
        if (!data->is_on) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            moby->sound_handle = -1;
            moby->fBE &= ~4;
            moby->collision = moby->moby_class->collision;
        }
        if (moby->sound_handle != -1 && !sound_is_playing_on_moby(moby, moby->sound_handle)) {
            moby->sound_handle = -1;
        }
        if (moby->sound_handle == -1) {
            moby->sound_handle = sound_play_moby(1, 4, moby);
        }
        data->state_frames = data->hold_frames;
        data->f1C += 0.05f;
        data->f1C = data->f1C < 1.0f ? data->f1C : 1.0f;
        if (moby_group_all_done(data->wait_group) || (moby->fBE & 4)) {
            message_cancel(0x2869, 1);
            message_cancel(0x286E, 1);
            message_cancel(0x286F, 1);
            message_cancel(0x2881, 1);
            message_cancel(0x32F8, 1);
            data->is_on = 1;
            func_L08_00670FB8(data->late_handler_group);
            func_L08_006710E8(data->early_handler_group);
        }
        if (data->is_on) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (enter_state(moby)) {
            sound_play_moby(0, 0, moby);
        }
        data->state_frames++;
        data->f1C = 0.0f;
        if (!(data->state_frames < data->hold_frames)) {
            moby_set_state(moby, 2, -1);
        }
        if (data->is_on) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    data->spin_angle = angle_add(data->spin_angle, 0.0008726647f);
    if (data->f1C > 0.0f) {
        callback_list_append(switch_box_draw_callbacks, switch_box_draw, moby);
        callback_list_append(switch_box_draw_callbacks, switch_draw_scrolling_quads_l13, moby);
    }
}
