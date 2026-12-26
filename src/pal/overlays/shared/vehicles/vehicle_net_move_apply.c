/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VehicleMoby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD0];
    vu0_q rotation;
} VehicleMoby;

typedef struct VehicleClassMethods {
    u8 pad0[0x90];
    void (*f90)(VehicleMoby *);
    u8 pad94[0x10];
    void (*fA4)(VehicleMoby *);
} VehicleClassMethods;

typedef struct Hero {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x140A];
    s32 f3A78;
} Hero;

typedef struct VehicleNetState {
    u8 pad0[0x20];
    u8 f20[0x90];
    vu0_q fB0;
    u8 padC0[0x150];
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x20];
    vu0_q f250;
    u8 pad260[0x10];
    vu0_q f270;
    vu0_q f280;
    vu0_q f290;
    vu0_q f2A0;
    VehicleMoby *moby;
    u8 pad2B4[4];
    Hero *driver;
    Hero *passenger;
    s32 f2C0;
    u8 pad2C4[0x14];
    u32 f2D8;
    u8 pad2DC[0x14];
    s32 f2F0;
    s32 f2F4;
    u8 pad2F8[0x2C];
    VehicleClassMethods *methods;
} VehicleNetState;

extern s32 level_game_time_pal[];
extern void vehicle_net_history_reset(u8 *, vu0_q *, s32);
extern void motion_track_update(u8 *, vu0_q *, s32 *);
extern void vehicle_clear_moby_tint(void *arg0);

/* Steps the object's move: eases its target position in, or runs the path step, then
   applies a pending snap and the owner's callbacks. */
void vehicle_net_move_apply(VehicleNetState *obj)
{
    VehicleMoby *owner;
    VehicleClassMethods *ops;
    vu0_q *snap;
    s32 time;

    snap = 0;
    owner = obj->moby;
    ops = obj->methods;
    if (obj->driver != 0 && obj->driver->f266D == 0 && (obj->driver->f3A78 & 1)) {
        return;
    }
    if (obj->passenger != 0 && obj->passenger->f266D == 0 && (obj->passenger->f3A78 & 1)) {
        return;
    }
    time = 0;
    if (obj->f2D8 & 1) {
        snap = &obj->f210;
        time = obj->f2C0;
        obj->f2D8 &= ~1;
    }
    if (obj->f2D8 & 2) {
        s32 n = obj->f2F4;
        f32 k = 1.0f - (f32)n / 25.0f;
        vu0_q step;
        vu0_q pos;

        obj->f2F4 = n - 1;
        step = obj->f2A0;
        pos = obj->f290;
        /* Move the bits of k into vf3.x, then scale step.xyz by it. */
        __asm__("qmtc2.ni %1, $vf3\n\tvmulx.xyz %0, %0, $vf3x"
                : "+j"(step)
                : "r"((s64)*(s32 *)&k) : "vf3");
        __asm__("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(step));
        obj->fB0 = pos;
        if (n - 1 <= 0) {
            vehicle_net_history_reset(obj->f20, &obj->fB0, level_game_time_pal[0]);
            obj->f250 = 0;
            obj->f2F0 = 0;
            obj->f2D8 = (obj->f2D8 & ~0x22) | 8;
        }
    } else {
        motion_track_update(obj->f20, snap, &time);
    }
    if (obj->f2D8 & 0x10) {
        time = obj->f2C0;
        obj->f2D8 = (obj->f2D8 & ~0x10) | 8;
        vehicle_net_history_reset(obj->f20, &obj->f270, time);
        vehicle_clear_moby_tint(obj);
        if (ops->f90 != 0) {
            ops->f90(owner);
        }
        owner->position = obj->f270;
        owner->rotation = obj->f280;
        obj->f210 = owner->position;
        obj->f220 = owner->rotation;
    }
    if (ops->fA4 != 0) {
        ops->fA4(owner);
    }
}
