/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct Moby {
    vu0_q f0;
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x60];
    s32 collision;
} Moby;

typedef struct VehicleGunPvars {
    u8 pad0[0x230];
    Moby *targets[12];
} VehicleGunPvars;

extern s32 is_multiplayer[2];

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Drops the targets of the list that are gone, dead, more than 70 units away or outside the view direction. */
void vehicle_gun_prune_targets(Moby *self, VehicleGunPvars *list, vu0_q facing) {
    s32 count = is_multiplayer[0] == 1 ? 6 : 12;
    s32 i;

    for (i = 0; i < count; i++) {
        Moby *target = list->targets[i];

        if (target != 0) {
            if (target->state == 0xFE) {
                list->targets[i] = 0;
            } else if (target->state == 0xFD) {
                list->targets[i] = 0;
            } else if ((target->f30 & 0x2000200000000ULL) == 0x200000000ULL) {
                list->targets[i] = 0;
            } else if (target->collision == 0) {
                list->targets[i] = 0;
            } else {
                vu0_q delta = vu0_sub_xyz(target->position, self->position);

                if (dot(delta, delta) > 4900.0f) {
                    list->targets[i] = 0;
                } else {
                    vu0_q unit = delta;

                    vu0_normalize(&unit);
                    if (dot(unit, vu0_from_quad(facing)) < 0.3f) {
                        list->targets[i] = 0;
                    }
                }
            }
        }
    }
}
