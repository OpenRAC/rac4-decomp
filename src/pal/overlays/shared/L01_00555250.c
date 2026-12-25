/* cflags: -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 style;
} Particle;

extern vu0_q D_221280;
extern vu0_q D_L00_00222390;
extern u8 *D_00298A58[];

extern void func_L01_00554F60(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00554D90(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern Particle *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Emits the smoke of one shot at a position: an optional burst, a ring, three slow puffs and, if asked, ten puffs that
 * fly in the given direction. The first argument is not used. */
void func_L01_00555250(void *unused, vu0_q position, vu0_q direction, u32 color, u32 color2, s32 burst, s32 trail, f32 scale) {
    vu0_q point;
    vu0_q velocity;
    Particle *particle;
    s32 i, j;

    if (burst != 0) {
        func_L01_00554F60(&D_221280, &position, 0, 0, 2, 0x1E, 0x28, 3.0f, 5.5f, 5.0f, 7.5f, 0.06f, 0.12f, 20.0f);
    }
    func_L01_00554D90(&D_221280, &position, &D_L00_00222390, 0, 5, 10, 15, 11.25f, 15.0f, 7.5f, 10.0f, 40.0f);
    for (i = 2; i >= 0; i--) {
        s32 kind;
        f32 spin;

        func_00473078(&point, 0.0f, 0.25f);
        point = vu0_add_xyz(point, position);
        kind = func_00472E70(-2, 2);
        spin = func_00472EB8(-1.4f, -2.4f);
        particle = func_00495C00(&point, &D_L00_00222390, 8, kind, color, color2, 42000.0f, 84000.0f, spin, 0);
        if (particle != 0) {
            particle->texture = D_00298A58[91][1];
            particle->style = func_00472E40(3) != 0 ? 0x48 : 0x44;
        }
    }
    if (trail != 0) {
        f32 end = scale * 126000.01f;

        for (j = 0; j < 10; j++) {
            f32 size, spin;
            s32 life, kind;

            func_00473078(&point, 0.0f, 0.15f);
            point = vu0_add_xyz(vu0_scale_xyz(direction, vu0_float_x(func_00472EB8(0.0f, 0.5f) * scale)), point);
            point = vu0_add_xyz(point, position);
            velocity = vu0_scale_xyz(direction, vu0_float_x(func_00472EB8(0.1f, 0.2f) * 0.020000001f));
            size = func_00472EB8(0.21000001f, 0.36f) * 210000.0f * scale;
            life = (func_00472E70(0x14, 0x1E) * 5 + 2) / 6;
            spin = func_00472EB8(-4.9f, -8.400001f);
            kind = func_00472E70(-2, 2);
            particle = func_00495C00(&point, &velocity, life, kind, 0x7F404040, 0, size, end, spin, 0);
            if (particle != 0) {
                particle->texture = D_00298A58[4][0];
                particle->style = func_00472E40(3) != 0 ? 0x48 : 0x44;
            }
        }
    }
}
