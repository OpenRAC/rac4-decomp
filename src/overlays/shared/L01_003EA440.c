/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q pos;
    u8 pad10[0x48 - 0x10];
    s32 f48;
} GunVars;

typedef struct {
    u8 pad0[0xD4];
    u8 *texture;
} TextureType;

extern u8 D_00222B50[8];
extern TextureType D_00298958[];
extern vu0_q func_L00_005EC1D0(f32, f32);
extern s32 rand_below(s32);
extern s32 func_L01_00677E70(s32);
extern u8 *func_00493888(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns a gun's muzzle flames: nine pairs of particles stepping back along the barrel. */
void func_L01_003EA440(u8 *gun) {
    GunVars *vars = *(GunVars **)(gun + 0xAC);
    /* The three axes of the gun's matrix, as an address. */
    u32 frame = (u32)gun + 0xC0;
    vu0_q pos[1];
    vu0_q jitter;
    vu0_q noise;
    vu0_q step;
    s32 count;
    s32 spin;
    s32 i;
    u8 *flame;
    f32 size = 0.2f;

    pos[0] = vars->pos;
    pos[0] = vu0_add_xyz(pos[0], vu0_scale_xyz(*(vu0_q *)(frame + 0x10), vu0_const_x(0xBDCCCCCD)));
    pos[0] = vu0_add_xyz(pos[0], vu0_scale_xyz(*(vu0_q *)(frame + 0x20), vu0_const_x(0x3E19999A)));
    step = *(vu0_q *)(frame + 0x20);
    step = vu0_scale_xyz(step, vu0_const_x(0xBD088889));
    count = 9;
    if (vars->f48 != 0) {
        count = func_L01_00677E70(vars->f48) * 2 - 1;
    }
    for (i = 0; i < count; i++) {
        noise = func_L00_005EC1D0(0.0f, 0.15f);
        jitter = vu0_add_xyz(pos[0], noise);
        spin = rand_below(0xFF);
        func_00493888(&jitter, D_00222B50, 4, 0x808080, spin, 127, 127, size * 210000.0f, size * 210000.0f, 0.0f, 1);
        flame = func_00493888(pos, D_00222B50, 4, 0x203080, spin, 16, 16, 262500.0f, 262500.0f, 0.0f, 1);
        if (flame != 0) {
            flame[2] = *D_00298958[0].texture;
        }
        pos[0] = vu0_add_xyz(pos[0], step);
    }
}
