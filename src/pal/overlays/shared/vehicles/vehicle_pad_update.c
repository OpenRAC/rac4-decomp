/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    u8 pad0[6];
    u8 x6;
    u8 x7;
    u8 pad8[0x50 - 8];
    f32 ring_strength;
} Vars;

typedef struct {
    u8 pad0[0x67];
    u8 state;
} Info;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
    u8 padB0[0x2B0 - 0xB0];
    Info *x2B0;
    u8 pad2B4[0x330 - 0x2B4];
    s32 x330;
} Moby;

extern s32 game_frame_count;
extern s32 draw_callbacks;

extern s32 func_L01_004DDB60(Moby *);
extern s32 vehicle_pad_moby_in_range(Moby *, Info *);
extern Moby *vehicle_get(s32);
extern s32 vehicle_get_count_level(void);
extern void callback_list_append_pal(s32 *a, void (*b)(void *), void *c);
extern void vehicle_pad_draw_rings(void *);

/* Every sixth frame checks which vehicles are on the pad, eases the ring strength towards a
   level for that state, and queues the ring drawing while it is above zero. */
void vehicle_pad_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Moby *vehicle;
    Info *vehicle_moby;
    s32 i;
    s32 occupancy;
    f32 target;
    f32 strength;

    if (func_L01_004DDB60(moby) == 0) {
        vars->x7 = 0;
        vars->ring_strength = MAX(vars->ring_strength - 0.060000002f, 0.0f);
        goto done;
    }
    if (0) {
    brk:
        vars->x7 = 2;
        goto after;
    }
    if (game_frame_count % 5 == 0) {
        vars->x7 = 0;
        i = 0;
        vehicle = vehicle_get(0);
        while (i < vehicle_get_count_level()) {
            if (vehicle != 0) {
                vehicle_moby = vehicle->x2B0;
                if (vehicle_moby != 0 && (vehicle->x330 != 0 || ((u32)(vehicle_moby->state - 7) >= 2 && vehicle_moby->state != 10))) {
                    if (vehicle_pad_moby_in_range(moby, vehicle_moby) != 0) {
                        if (vehicle->x330 != 0) {
                            goto brk;
                        }
                        vars->x7 = 1;
                    }
                }
            }
            i++;
            vehicle = vehicle_get(i);
        }
    }
after:
    occupancy = vars->x7;
    if (occupancy == 0) {
        target = 1.0f;
        strength = vars->ring_strength;
    } else if (vars->x6 != 0) {
        target = 0.5f;
        strength = vars->ring_strength;
    } else {
        target = 0.1f;
        strength = vars->ring_strength;
        if (occupancy == 2) {
            target = 0.0f;
        }
    }
    if (target < strength) {
        vars->ring_strength = MAX(target, strength - 0.060000002f);
    } else if (strength < target) {
        vars->ring_strength = MIN(target, strength + 0.060000002f);
    }
done:
    if (vars->ring_strength > 0.0f) {
        callback_list_append_pal(&draw_callbacks, vehicle_pad_draw_rings, moby);
    }
}
