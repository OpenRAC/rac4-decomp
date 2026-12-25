/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x33E];
    u8 f33E;
} DriverVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    DriverVars *fAC;
    u8 padB0[8];
    struct Moby *fB8;
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x48];
    s32 f48;
    u8 pad4C[0x7C];
    s16 surface[4];
    u8 padD0[0x1A0];
    vu0_q feet[4];
} WalkerVars;

typedef struct {
    f32 f0;
    s32 f4;
} Settings;

extern s32 game_frame_count[2];
extern s32 D_L00_00222390[2];

extern Settings *func_00476F70(Moby *);
extern s32 func_L01_004F5288(s32);
extern f32 func_00472F70(void);
extern s32 func_00472E70(s32, s32);
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void func_00474E58(Moby *, Moby *, s32, vu0_q, vu0_q, f32);

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Dust at the four contacts of a vehicle that touch burning ground; the driver is hurt by it as well. velocity is read before
 * it is set, as on the disc: only its w is left, and that is set later. */
void func_L01_004F4C58(Moby *moby, WalkerVars *vars) {
    s32 count = 0;
    Settings *settings = func_00476F70(moby->fB8);
    vu0_q *contact = vars->feet;
    s32 i;

    for (i = 0; i < 4; i++, contact++) {
        if (func_L01_004F5288(vars->surface[i])) {
            f32 heading[2];
            vu0_q velocity;
            vu0_q drag;
            vu0_q position;
            vu0_q *way = &velocity;
            vu0_q *slowing = &drag;
            vu0_q lanes;
            s32 vf15;

            count++;
            position = vu0_add_xyz(*contact, pack(vu0_xy_const(0, 0), vu0_z_const(0x3E4CCCCD)));
            lanes = vu0_call_c60(func_00472F70(), vf15);
            heading[0] = vec_x(lanes);
            heading[1] = vec_x(__builtin_prot3w(lanes));
            velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(heading[1] * 0.050000004f, heading[0] * 0.050000004f), vu0_pair_const_q(0, 0)));
            velocity = vu0_set_z(velocity, vu0_lit_x(0.18f));
            drag = vu0_scale_xyz(velocity, vu0_lit_x(0.5f));
            drag = vu0_scale_z(drag, vu0_lit_x(0.2f));
            velocity = vu0_set_w(velocity, vu0_w_bits(0x3F400000));
            drag = vu0_set_w(drag, vu0_w_bits(0x3ECCCCCD));
            func_L00_0060C1A0(&position, way, slowing, 0x80787C80, 0x1050585C, 2, func_00472E70(0x19, 0x21), 0, -1);
        }
    }
    if (count != 0 && !(settings->f0 <= 0.0f)) {
        Moby *driver = moby->fB8;

        if (driver->fBC != 0x2038 || driver->fAC->f33E == 0) {
            f32 time = settings->f4;
            f32 seconds = time / 15.0f;

            func_00474E58(driver, NULL, 0x801, moby->f10, *(vu0_q *)D_L00_00222390, seconds * 0.020000001f * 39.0f);
            vars->f48 = game_frame_count[0];
        }
    }
}
