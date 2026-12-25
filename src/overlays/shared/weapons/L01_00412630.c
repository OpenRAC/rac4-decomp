/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;
} Moby412630;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
} Data412630;

typedef struct {
    u8 pad0[0x5C0];
    vu0_q f5C0;
    u8 pad5D0[0x2660 - 0x5D0];
    u8 f2660;
} Hero412630;

typedef struct {
    vu0_q scale;
    vu0_q pos;
} Beam2676C0;

extern Beam2676C0 D_002676C0[];
extern s32 timer_tick(s32 *);
extern void func_00461240(s32);
extern s32 point_light_add_dynamic(void *, f32, u32, f32);
extern void moby_joint_world_position(void *, s32, vu0_q *);

/* Keeps the beam at the end of an object's joint, pointing back or ahead, and shrinks it as its time runs out. */
void func_L01_00412630(u8 *moby, Hero412630 *hero) {
    Data412630 *data = *(Data412630 **)(moby + 0xAC);
    vu0_q joint;
    vu0_q offset;

    if (data->f24 == 0) {
        return;
    }
    if (timer_tick(&data->f24)) {
        if (data->f20 >= 0) {
            func_00461240(data->f20);
        }
        data->f20 = -1;
        return;
    }
    if (data->f20 == -1) {
        data->f20 = point_light_add_dynamic(moby + 0x10, 10.0f, 0xFF0000FF, 0.0f);
    }
    if (data->f20 >= 0) {
        f32 t;

        moby_joint_world_position(moby, 0, &joint);
        if (hero->f2660) {
            offset = vu0_resize_at(&((Moby412630 *)moby)->fD0, -1.5f);
        } else {
            offset = vu0_resize_at(&hero->f5C0, 1.5f);
        }
        (&D_002676C0[0].pos)[data->f20 * 2] = vu0_add_xyz(joint, offset);
        (&D_002676C0[0].pos)[data->f20 * 2] = vu0_set_w((&D_002676C0[0].pos)[data->f20 * 2], vu0_w_bits(0x41200000));
        t = (f32)data->f24 / 30.0f;
        {
            u64 zw = vu0_pair_const(0, 0);

            (&D_002676C0[0].pos)[data->f20 * 2 - 1] = vu0_set_xyz((&D_002676C0[0].pos)[data->f20 * 2 - 1], vu0_pack(vu0_pair_floats(t * 0.75f, t), zw));
        }
    }
}
