/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    u8 pad0[6];
    u8 x6;
    u8 x7;
    u8 pad8[0x50 - 8];
    f32 x50;
} Vars;

typedef struct {
    u8 pad0[0x67];
    u8 x67;
} Info;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
    u8 padB0[0x2B0 - 0xB0];
    Info *x2B0;
    u8 pad2B4[0x330 - 0x2B4];
    s32 x330;
} Moby;

extern s32 game_frame_count;
extern s32 draw_callbacks;

extern s32 func_L01_004DBBC0(Moby *);
extern s32 func_L01_004DBC38(Moby *, Info *);
extern Moby *func_0053CC58(s32);
extern s32 func_L01_006ACB58(void);
extern void callback_list_append(s32 *a, void (*b)(void *), void *c);
extern void vehicle_pad_draw_rings(void *);

/* Every sixth frame checks which vehicles are on the pad, eases the ring strength towards a
   level for that state, and queues the ring drawing while it is above zero. */
void vehicle_pad_update(Moby *moby) {
    Vars *vars = moby->xAC;
    Moby *vehicle;
    Info *vehicle_moby;
    s32 i;
    s32 occupancy;
    f32 target;
    f32 strength;

    if (func_L01_004DBBC0(moby) == 0) {
        vars->x7 = 0;
        vars->x50 = MAX(vars->x50 - 0.05f, 0.0f);
        goto done;
    }
    if (0) {
    brk:
        vars->x7 = 2;
        goto after;
    }
    if (game_frame_count % 6 == 0) {
        vars->x7 = 0;
        i = 0;
        vehicle = func_0053CC58(0);
        while (i < func_L01_006ACB58()) {
            if (vehicle != 0) {
                vehicle_moby = vehicle->x2B0;
                if (vehicle_moby != 0 && (vehicle->x330 != 0 || ((u32)(vehicle_moby->x67 - 7) >= 2 && vehicle_moby->x67 != 10))) {
                    if (func_L01_004DBC38(moby, vehicle_moby) != 0) {
                        if (vehicle->x330 != 0) {
                            goto brk;
                        }
                        vars->x7 = 1;
                    }
                }
            }
            i++;
            vehicle = func_0053CC58(i);
        }
    }
after:
    occupancy = vars->x7;
    if (occupancy == 0) {
        target = 1.0f;
        strength = vars->x50;
    } else if (vars->x6 != 0) {
        target = 0.5f;
        strength = vars->x50;
    } else {
        target = 0.1f;
        strength = vars->x50;
        if (occupancy == 2) {
            target = 0.0f;
        }
    }
    if (target < strength) {
        vars->x50 = MAX(target, strength - 0.05f);
    } else if (strength < target) {
        vars->x50 = MIN(target, strength + 0.05f);
    }
done:
    if (vars->x50 > 0.0f) {
        callback_list_append(&draw_callbacks, vehicle_pad_draw_rings, moby);
    }
}
