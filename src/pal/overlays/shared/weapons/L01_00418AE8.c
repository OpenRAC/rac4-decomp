/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xD4];
    u8 *xD4;
} ParticleTable;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} EmitterVars;

typedef struct {
    u8 pad0[0xAC];
    EmitterVars *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Emitter;

extern ParticleTable D_00298A58;

extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_005943B8(vu0_q *, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/*
 * vu0_turn_xyz on a vector in memory, with the accumulator of the caller, so that two
 * rotations in a row stay in order.
 */
#define rotate(v, m, acc)                                                                          \
    __extension__({                                                                                \
        vu0_q v_ = *(v), r_;                                                                       \
        __asm__("vmove.w %0, $vf0" : "=j"(r_));                                                    \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v_));                     \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v_));          \
        __asm__("vmaddz.xyz %0, %2, %3z"                                                           \
                : "=j"(r_) : "l"(acc), "j"((m)[2]), "j"(v_), "0"(r_));                             \
        *(v) = r_;                                                                                 \
    })

/* Turns two vectors by the same matrix. */
static __inline__ void rotate_two(vu0_q *a, vu0_q *b, const vu0_q *m) {
    s32 acc;

    rotate(a, m, acc), rotate(b, m, acc);
}

/* Sprays three particles out of the emitter, in a narrow cone along its x axis. */
void func_L01_00418AE8(Emitter *emitter) {
    vu0_q position;
    vu0_q velocity;
    EmitterVars *vars = emitter->vars;
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 color, life, spin;
        f32 speed, reach, size;
        u8 *particle;

        func_L01_005943B8(&position, 0.4f);
        position = vu0_set_z(position, vu0_float_x(vec_x(position)));
        speed = func_00472EB8(0.040000003f, 0.040000003f);
        velocity = vu0_scale_xyz(position, vu0_float_x(speed));
        reach = func_00472EB8(0.0f, 30.0f);
        position = vu0_set_x(position, vu0_float_x(reach));
        rotate_two(&position, &velocity, emitter->matrix);
        position = vu0_add_xyz(position, vars->position);
        color = func_00454480(0x80804020, 0x80808080, func_00472EB8(0.0f, 1.0f));
        life = func_00472E70(0x2A, 0x3A);
        size = func_00472EB8(0.35f, 0.625f);
        spin = func_00472E70(-2, 2);
        particle = func_00495C00(&position, &velocity, life, spin, color, color & 0xFFFFFF,
                                 size * 210000.0f, 52500.0f, 0.3f, 0);
        if (particle) {
            particle[2] = D_00298A58.xD4[0];
            particle[3] = func_00472E40(3) ? 0x48 : 0x44;
        }
    }
}
