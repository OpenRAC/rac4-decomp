/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class23A8;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x4B8 - 0x140];
    f32 f4B8;
    u8 pad4BC[0x4DC - 0x4BC];
    u8 f4DC;
    u8 pad4DD[0x4F0 - 0x4DD];
    vu0_q f4F0;
} Vars23A8;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class23A8 *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars23A8 *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rot;
} Moby23A8;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        u8 b;
        s32 i;
    } fC;
    vu0_q f10;
} Msg23A8;

extern s32 D_221280;
extern void func_L01_004C27D0(Moby23A8 *);
extern void func_L01_004C3A20(void);
extern void func_L01_005B00B8(Moby23A8 *, f32, f32);
extern void func_L01_005B04F8(Moby23A8 *, f32, vu0_q);
extern s32 func_00481900(Moby23A8 *, s32, void (*)(void), s32, s32, s32, f32);
extern void func_00474368(Moby23A8 *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_L01_00553130(void *, Moby23A8 *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_005B4F98(Moby23A8 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a command sent to the trooper: walk in, appear near the spot, jump in, move to a
   point, or teleport there. */
void func_L01_004C41F8(Moby23A8 *moby, s32 command, Msg23A8 *params) {
    Vars23A8 *pvars = moby->vars;

    switch (command) {
    case 0:
        func_L01_004C27D0(moby);
        moby->f70 = moby->f24->f24 * params->f8;
        func_L01_005B00B8(moby, params->f0 * 0.020000001f, params->f4 * 0.020000001f);
        func_00481900(moby, 2, func_L01_004C3A20, 0, 0, 0, 0.0f);
        pvars->f13C = params->fC.i;
        func_00474368(moby, 1, -1);
        break;
    case 3:
        func_L01_004C27D0(moby);
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 y = func_00472EB8(-1.0f, 1.0f);

            moby->pos = vu0_add_y(moby->pos, vu0_float_x(y));
        }
        {
            f32 x = func_00472EB8(-1.0f, 1.0f);

            moby->pos = vu0_add_x(moby->pos, vu0_float_x(x));
        }
        ((f32 *)&moby->rot)[2] = func_00472F70();
        func_L01_005B00B8(moby, 0.120000005f, 0.120000005f);
        func_00481900(moby, 2, func_L01_004C3A20, 0, 0, 0, 0.0f);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        func_L01_004C27D0(moby);
        if (((u8 *)params)[0xD] != 0) {
            vu0_q dest = params->f10;

            func_L01_005B04F8(moby, params->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            func_L01_005B00B8(moby, params->f0 * 0.020000001f, params->f4 * 0.020000001f);
        }
        func_00481900(moby, 2, func_L01_004C3A20, 0, 0, 0, 0.0f);
        if (params->fC.b != 0) {
            func_L01_00553130(&D_221280, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        func_00474368(moby, 1, -1);
        break;
    case 2:
        func_L01_004C27D0(moby);
        pvars->f4F0 = *(vu0_q *)params;
        pvars->f4B8 = *(f32 *)&params->f10;
        func_00474368(moby, 9, -1);
        break;
    case 4:
        func_L01_004C27D0(moby);
        moby->f70 = moby->f24->f24 * *(f32 *)((u8 *)params + 0x14);
        func_L01_005B04F8(moby, *(f32 *)&params->f10, *(vu0_q *)params);
        func_00481900(moby, 2, func_L01_004C3A20, 0, 0, 0, 0.0f);
        func_00474368(moby, 1, -1);
        break;
    case 5:
        func_L01_004C27D0(moby);
        moby->pos = *(vu0_q *)params;
        moby->rot = params->f10;
        moby->f34 = (moby->f34 & 0xFF7F) | 0x800;
        pvars->f4DC = 1;
        func_L01_005B4F98(moby, 0xD, -1, 4, 0xC, 0xFFFF, 0xFFFF, -1, -1);
        func_00474368(moby, 1, -1);
        break;
    }
}
