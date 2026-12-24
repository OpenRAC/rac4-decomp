/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
} Driver;
typedef struct {
    u8 pad0[0x94];
    void (*f94)(void *);
} Class;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Limits;
typedef struct {
    u8 pad0[0x20];
    u8 v20[0x10];
    u8 pad30[0x80];
    vu0_q fB0;
    u8 padC0[0x50];
    Limits *f110;
    u8 pad114[0xC];
    vu0_q f120;
    u8 pad130[0xC0];
    vu0_q f1F0;
    vu0_q f200;
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x80];
    void *moby;
    u8 pad2B4[4];
    Driver *driver;
    u8 pad2BC[4];
    s32 sent;
    u8 pad2C4[0x14];
    u32 flags;
    u8 pad2DC[4];
    u8 f2E0;
    u8 pad2E1[0xF];
    f32 f2F0;
    u8 pad2F4[0x30];
    Class *cls;
} Vehicle;

extern void func_0054B010(u8 *, vu0_q *, s32);
extern void func_L00_007040C8(u8 *);
extern f32 func_00453BF8(f32, f32);
extern void func_L00_006EF3D8(void *, s32, s32, s32, s32);
extern void func_L00_00704828(u8 *, vu0_q *, s32);
extern void func_L00_006F39D8(void *);

static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(b, a);
    vu0_q sum[1];
    sum[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Per-frame movement of a vehicle: when this console drives it, runs the class's drive callback, updates the
   motion tracker and sends the state when it has moved or turned far enough or a correction is due; otherwise
   a remotely driven vehicle follows the received state. */
void func_L00_006F3BC8(Vehicle *vehicle, s32 time) {
    s32 send = 0;
    Class *cls = vehicle->cls;

    if (vehicle->flags & 8) {
        return;
    }
    if (vehicle->driver != 0) {
        if (vehicle->driver->f266D == 0) {
            vehicle->flags = (vehicle->flags | 0x20) & 0xFFFFFFFB;
        } else {
            vehicle->flags = (vehicle->flags | 4) & 0xFFFFFFDF;
        }
    }
    if ((*(unsigned long *)&vehicle->flags & 6) == 6 || (vehicle->driver != 0 && vehicle->driver->f266D != 0)) {
        if (cls->f94 != 0) {
            cls->f94(vehicle->moby);
        }
        if ((*(unsigned long *)&vehicle->flags & 0x802) == 0x802 && vehicle->f2F0 == 0.0f && vehicle->f2E0 == 0) {
            vehicle->flags &= 0xFFFFF7F9;
            func_0054B010(vehicle->v20, &vehicle->f1F0, time);
            send = 1;
            vehicle->flags |= 8;
        } else {
            vehicle->f120 = vehicle->f1F0;
            func_L00_007040C8(vehicle->v20);
        }
        if (time >= vehicle->sent + 0x43) {
            s32 moved = vehicle->f110->f14 < distance_squared(vehicle->f1F0, vehicle->fB0);
            if (moved) {
                send = 1;
            }
            if (func_00453BF8(((f32 *)&vehicle->f220)[0], ((f32 *)&vehicle->f200)[0]) > 0.1f ||
                func_00453BF8(((f32 *)&vehicle->f220)[1], ((f32 *)&vehicle->f200)[1]) > 0.1f ||
                func_00453BF8(((f32 *)&vehicle->f220)[2], ((f32 *)&vehicle->f200)[2]) > 0.1f) {
                send = 1;
            }
        }
        if (send != 0) {
            func_L00_006EF3D8(vehicle, time, 0, ((s32)vehicle->flags >> 3) & 1, 0);
            vehicle->f210 = vehicle->f1F0;
            vehicle->sent = time;
            vehicle->f220 = vehicle->f200;
            func_L00_00704828(vehicle->v20, &vehicle->f210, time);
        }
    } else if (vehicle->flags & 0x20) {
        func_L00_006F39D8(vehicle);
    }
}
