/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C];
    f32 effect;
    u8 pad30[0x20];
    u8 active;
    u8 pad51[0x1F];
    vu0_q origin;
    vu0_q previous;
    vu0_q direction;
    u8 padA0[0xC];
    f32 distance;
} Probe;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Probe *probe;
} ProbeObject;

extern vu0_q D_00239860[];
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_L01_0042C228(u8 *, vu0_q, f32);

/* On impact, spawn the effect and set the radius from the hit point. */
void func_L01_0042C3A0(ProbeObject *obj)
{
    Probe *probe = obj->probe;
    vu0_q scratch[2], weight, delta;

    if (func_004416B0(&probe->previous, &obj->position, 1, 0, 0)) {
        func_L01_0042C228((u8 *)obj, D_00239860[0], probe->effect);
        do {
            delta = vu0_sub_xyz(D_00239860[0], probe->origin);
            weight = vu0_ones();
            delta = vu0_square(delta);
            weight = vu0_sum_xyz(delta, weight);
        } while (0);
        scratch[1] = vu0_length_x(&scratch[0], weight, delta);
        probe->distance = vu0_read_x(scratch[1]) + 0.25f;
    }
    probe->previous = obj->position;
}
