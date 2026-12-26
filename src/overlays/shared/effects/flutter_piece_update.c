/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[0x1C - 0x10];
    s32 life_frames;
    f32 min_fall_speed;
    s32 swing_direction;
    f32 yaw_spin;
    f32 swing_speed;
} FlutterPieceVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 b31;
    u8 pad32[0xAC - 0x32];
    FlutterPieceVars *pvars;
    u8 padB0[0xF0 - 0xB0];
    f32 roll;
    u8 padF4[4];
    f32 yaw;
} FlutterPieceMoby;

f32 flutter_piece_drag[1] = { 0.97f };
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_byte(void *);
extern void moby_delete(u8 *);

static __inline__ vu0_q mul_x(vu0_q v, vu0_q k) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

static __inline__ vu0_q mul_y(vu0_q v, vu0_q k) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q a) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q lower_z(vu0_q v, vu0_q k) {
    vu0_q out = v;
    __asm__("vsubx.z %0, %0, %1x" : "+j"(out) : "j"(k));
    return out;
}

/* Moves a fluttering piece: drag and fall on its velocity, swinging spin, and removal when its life ends. */
void flutter_piece_update(FlutterPieceMoby *moby) {
    FlutterPieceVars *pvars = moby->pvars;
    f32 roll;

    moby->pos = vu0_add_xyz(moby->pos, pvars->velocity);
    pvars->velocity = mul_x(pvars->velocity, vu0_load_x(flutter_piece_drag[0]));
    pvars->velocity = mul_y(pvars->velocity, vu0_load_x(flutter_piece_drag[0]));
    pvars->velocity = lower_z(pvars->velocity, vu0_const_x(0x3B360B61));
    pvars->velocity = max_z(pvars->velocity, vu0_load_x(pvars->min_fall_speed));
    moby->yaw = angle_add(moby->yaw, pvars->yaw_spin);
    roll = angle_add(moby->roll, pvars->swing_speed * (f32)pvars->swing_direction);
    moby->roll = roll;
    if (0.7853982f < fabs_asm(roll)) {
        pvars->swing_direction = -pvars->swing_direction;
    }
    if (timer_tick(&pvars->life_frames) != 0 || moby->b31 == 0) {
        moby_delete((u8 *)moby);
        return;
    }
    if (pvars->life_frames < 30 && timer_tick_byte(&moby->opacity) != 0) {
        moby_delete((u8 *)moby);
    }
}
