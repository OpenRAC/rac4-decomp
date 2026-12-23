/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
} ParticleTable;

extern ParticleTable D_002954D8;
extern s32 D_00223450;
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_00477B90(f32 range);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern u8 *func_00493888(vu0_q *position, vu0_q *velocity, s32 life, s32 color,
                         s32 spin, s32 alpha, s32 flags, f32 size, f32 grow, f32 fade, s32 mode);

/* Throws one to three sparks from around the given point: each an orange glow with a smaller white core. */
void func_L02_0047EF90(vu0_q *origin) {
    vu0_q position;
    vu0_q velocity;
    vu0_q offset;
    s32 n;
    s32 i;
    s32 spin;
    s32 life;
    u8 tint;
    f32 speed;
    f32 heading;
    f32 elevation;
    f32 size;
    u8 *particle;

    n = func_00472590(1, 3);
    for (i = 0; i < n; i++) {
        position = *origin;
        offset = func_00477B90(0.3f);
        position = vu0_add_xyz(position, offset);
        tint = 0;
        speed = func_004725D8(3.0f, 5.5f) * 0.016666668f;
        heading = func_00472690();
        elevation = func_004725D8(1.0471976f, 3.1415927f);
        velocity = func_004FE850(&D_00223450, speed, heading, elevation);
        spin = func_00472560(2) == 0 ? 3 : 0xFD;
        life = func_00472590(20, 40);
        size = func_004725D8(0.25f, 0.75f) * 210000.0f;
        particle = func_00493888(&position, &velocity, life, 0xFF8020, spin, 0x7F, 0, size, size, 0.0027222224f, 0);
        if (particle != 0) {
            particle[2] = D_002954D8.sprite[0];
            tint = particle[8] + 0x20;
        }
        size *= 0.3f;
        particle = func_00493888(&position, &velocity, life, 0xFFFFFF, spin, 0x7F, 0x40, size, size, 0.0027222224f, 0);
        if (particle != 0) {
            particle[8] = tint;
            particle[2] = D_002954D8.sprite[0];
        }
    }
}
