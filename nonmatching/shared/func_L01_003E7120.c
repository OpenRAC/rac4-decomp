/* Not matching yet: BYTES 82/296 (tools/try_func.py func_L01_003E7120 --diff). Not part of the build. */
/* cflags: -G0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00300550;
typedef struct {
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 padC[0x1C - 0xC];
    s32 life_frames;
    f32 min_fall_speed;
    s32 swing_direction;
    f32 yaw_spin;
    f32 swing_speed;
} FlutterPieceVars;
typedef struct {
    u8 pad0[0x10];
    V_00300550 pos;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 b31;
    u8 pad32[0x68 - 0x32];
    FlutterPieceVars *pvars;
    u8 pad6C[0xF0 - 0x6C];
    f32 roll;
    u8 padF4[4];
    f32 yaw;
} FlutterPieceMoby;
extern f32 D_00220D98;
extern f32 func_00453B10(f32, f32);
extern s32 func_004534D0(void *);
extern s32 func_00453568(void *);
extern void func_0046BDD0(u8 *);

void func_L01_003E7120(FlutterPieceMoby *moby) {
    FlutterPieceVars *pvars = moby->pvars;
    f32 roll;

    vec_add_ab(&moby->pos, &moby->pos, pvars);
    pvars->velocity_z = pvars->velocity_z - 0.004f;
    pvars->velocity_x = pvars->velocity_x * D_00220D98;
    pvars->velocity_y = pvars->velocity_y * D_00220D98;
    if (pvars->velocity_z < pvars->min_fall_speed) {
        pvars->velocity_z = pvars->min_fall_speed;
    }
    moby->yaw = func_00453B10(moby->yaw, pvars->yaw_spin);
    roll = func_00453B10(moby->roll, pvars->swing_speed * (f32)pvars->swing_direction);
    moby->roll = roll;
    if (0.7853982f < fabs_asm(roll)) {
        pvars->swing_direction = -pvars->swing_direction;
    }
    if (func_004534D0(&pvars->life_frames) != 0 || moby->b31 == 0) {
        func_0046BDD0((u8 *)moby);
        return;
    }
    if (pvars->life_frames < 25 && func_00453568(&moby->opacity) != 0) {
        func_0046BDD0((u8 *)moby);
    }
}
