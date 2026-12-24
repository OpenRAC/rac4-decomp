/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern u8 *D_00298A2C[];
extern s32 D_00222B50[2];
extern u8 D_00222A9C;
extern void func_0047ACC0(vu0_q, s32);
extern s16 func_004EDE40(s32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern s32 func_004534D0(void *);
extern void func_0046BDD0(void *);
extern s32 func_00472560(s32);
extern u8 *func_00493888(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_004493E8(void *, void (*)(void), void *);
extern void func_0041C3E8(void);

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 flag;
    u8 pad21[0xAC - 0x21];
    u8 *pvars;
} Spark;

static __inline__ s32 out_of_bounds(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f)
        r = 1;
    return r;
}

/* Advances the emitter, spawns its paired particles and drops it outside the level. */
void func_L01_0041C110(Spark *moby) {
    u8 *state = moby->pvars;
    vu0_q *pos = &moby->pos;
    vu0_q p;
    u8 *particle;
    s32 phase;

    func_0047ACC0(moby->pos, 1);
    if (func_004EDE40(0)) {
        func_004EDD90(pos, pos, 0);
        func_004EDD90((vu0_q *)(state + 0x50), (vu0_q *)(state + 0x50), 0);
        func_004EDD90((vu0_q *)state, (vu0_q *)state, 0);
    }
    if (moby->flag == 0) {
        *(vu0_q *)(state + 0x50) = vu0_add_xyz(*(vu0_q *)(state + 0x50), *(vu0_q *)(state + 0x20));
        if (func_004534D0(state + 0x38)) {
            func_0046BDD0(moby);
            return;
        }
        p = vu0_resize_copy(*(vu0_q *)(state + 0x20), -0.5f);
        p = vu0_add_xyz(moby->pos, p);
        phase = func_00472560(0xFF);
        particle = func_00493888(&p, D_00222B50, 2, 0x202080, phase, 0x20, 0x10, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle)
            particle[2] = *D_00298A2C[0];
        phase = (phase + 0x80) % 0xFF;
        particle = func_00493888(&p, D_00222B50, 2, 0x204080, phase, 0x20, 0x10, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle)
            particle[2] = *D_00298A2C[0];
        func_004493E8(&D_00222A9C, func_0041C3E8, moby);
    }
    if ((u8)out_of_bounds(moby->pos))
        func_0046BDD0(moby);
}
