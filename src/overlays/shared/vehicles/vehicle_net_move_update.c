/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
} Hero;
typedef struct {
    u8 pad0[0x94];
    void (*f94)(void *);
} Class;
typedef struct {
    u8 pad0[0x14];
    f32 send_distance_squared;
} VehicleNetLimits;
typedef struct {
    u8 pad0[0x20];
    u8 v20[0x10];
    u8 pad30[0x80];
    vu0_q fB0;
    u8 padC0[0x50];
    VehicleNetLimits *net_limits;
    u8 pad114[0xC];
    vu0_q f120;
    u8 pad130[0xC0];
    vu0_q position;
    vu0_q rotation;
    vu0_q net_position;
    vu0_q net_rotation;
    u8 pad230[0x80];
    void *moby;
    u8 pad2B4[4];
    Hero *driver;
    u8 pad2BC[4];
    s32 sent;
    u8 pad2C4[0x14];
    u32 flags;
    u8 pad2DC[4];
    u8 airborne;
    u8 pad2E1[0xF];
    f32 speed;
    u8 pad2F4[0x30];
    Class *cls;
} Vehicle;

extern void vehicle_net_history_reset(u8 *, vu0_q *, s32);
extern void motion_track_predict_now(u8 *);
extern f32 angle_distance(f32, f32);
extern void vehicle_state_send(void *, s32, s32, s32, s32);
extern void position_filter_add_sample(u8 *, vu0_q *, s32);
extern void vehicle_net_move_apply(void *);

/* Returns the squared distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(b, a);
    vu0_q sum[1];
    sum[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Per-frame movement of a vehicle: when this console drives it, runs the class's drive callback, updates the
   motion tracker and sends the state when it has moved or turned far enough or a correction is due; otherwise
   a remotely driven vehicle follows the received state. */
void vehicle_net_move_update(Vehicle *vehicle, s32 time) {
    s32 send = 0;
    Class *cls = vehicle->cls;

    if (vehicle->flags & 8) {
        return;
    }
    if (vehicle->driver != 0) {
        if (vehicle->driver->is_local == 0) {
            vehicle->flags = (vehicle->flags | 0x20) & 0xFFFFFFFB;
        } else {
            vehicle->flags = (vehicle->flags | 4) & 0xFFFFFFDF;
        }
    }
    if ((*(unsigned long *)&vehicle->flags & 6) == 6 || (vehicle->driver != 0 && vehicle->driver->is_local != 0)) {
        if (cls->f94 != 0) {
            cls->f94(vehicle->moby);
        }
        if ((*(unsigned long *)&vehicle->flags & 0x802) == 0x802 && vehicle->speed == 0.0f && vehicle->airborne == 0) {
            vehicle->flags &= 0xFFFFF7F9;
            vehicle_net_history_reset(vehicle->v20, &vehicle->position, time);
            send = 1;
            vehicle->flags |= 8;
        } else {
            vehicle->f120 = vehicle->position;
            motion_track_predict_now(vehicle->v20);
        }
        if (time >= vehicle->sent + 0x43) {
            s32 moved = vehicle->net_limits->send_distance_squared < distance_squared(vehicle->position, vehicle->fB0);
            if (moved) {
                send = 1;
            }
            if (angle_distance(((f32 *)&vehicle->net_rotation)[0], ((f32 *)&vehicle->rotation)[0]) > 0.1f ||
                angle_distance(((f32 *)&vehicle->net_rotation)[1], ((f32 *)&vehicle->rotation)[1]) > 0.1f ||
                angle_distance(((f32 *)&vehicle->net_rotation)[2], ((f32 *)&vehicle->rotation)[2]) > 0.1f) {
                send = 1;
            }
        }
        if (send != 0) {
            vehicle_state_send(vehicle, time, 0, ((s32)vehicle->flags >> 3) & 1, 0);
            vehicle->net_position = vehicle->position;
            vehicle->sent = time;
            vehicle->net_rotation = vehicle->rotation;
            position_filter_add_sample(vehicle->v20, &vehicle->net_position, time);
        }
    } else if (vehicle->flags & 0x20) {
        vehicle_net_move_apply(vehicle);
    }
}
