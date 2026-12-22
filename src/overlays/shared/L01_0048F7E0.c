/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
    u8 pad168[0x1A0 - 0x168];
    u8 *x1A0;
    u8 pad1A4[0x1F0 - 0x1A4];
    u8 *x1F0;
} PalParticleTable;

extern PalParticleTable D_00298958;
extern u8 *func_00493888(vu0_q *position, vu0_q *velocity, s32 life, s32 color,
                         s32 spin, s32 alpha, s32 flags, f32 size, f32 grow, f32 fade, s32 mode);

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

extern s32 D_002239D0;
extern vu0_q func_00477B90(f32 range);
extern s32 func_00472590(s32 a0, s32 a1);
extern s32 func_00472560(s32 a0);
extern f32 func_004725D8(f32 a0, f32 a1);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);

/* Spawns 60 particles around self->f10 with a random direction, color, size, growth and fade. */
void func_L01_0048F7E0(Type2 *self)
{
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 59; i >= 0; i--) {
        vu0_q offset = func_00477B90(0.5f);
        vu0_q direction;
        vu0_q drift;
        f32 a;
        f32 b;
        f32 c;
        s32 life;
        s32 color;
        f32 size;
        f32 grow;
        f32 fade;
        u8 *particle;

        position = vu0_add_xyz(self->f10, offset);
        a = func_004725D8(0.13333334f, 0.20000002f);
        b = func_00472690();
        c = func_004725D8(0.0f, 0.785398f);
        direction = func_004FE850(&D_002239D0, a, b, c);
        drift = func_00477B90(0.016666668f);
        velocity = vu0_add_xyz(direction, drift);
        life = func_00472590(40, 80);
        color = func_00453C68(0x808080, 0xFFFFFF, func_004725D8(0.0f, 1.0f));
        size = func_004725D8(210000.0f, 262500.0f);
        grow = func_004725D8(525000.0f, 840000.0f);
        fade = func_004725D8(0.0013888889f, 0.0027777778f);
        particle = func_00493888(&position, &velocity, life, color, func_00472560(2) ? 1 : -1, 0x60, 0,
                                 size, grow, fade, 0);
        if (particle != NULL) {
            particle[2] = D_00298958.x1F0[1];
            particle[3] = 0x44;
        }
    }
}
