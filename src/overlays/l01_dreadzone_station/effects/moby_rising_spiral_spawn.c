/* cflags: @divpad -fno-rerun-loop-opt -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q dir;
    f32 spin;
    f32 speed;
    s32 life;
    u8 *owner;
    f32 scale;
    u8 pad24[0xC];
} Spiral;

extern Spiral rising_marks[24];
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);

/* One vector copied to another. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *in) {
    *out = *in;
}

/* The sum of two points. */
static __inline__ void add_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Degrees to radians, in place. */
static __inline__ void to_radians(f32 *angle) {
    *angle *= 0.017453292f;
}

/* A rate a second to a rate a frame, in place. */
static __inline__ void per_frame(f32 *rate) {
    *rate *= 0.016666668f;
}

/* Takes a free rising spiral for the owner and gives it a random turn, speed and radius, to the side of the owner. */
void moby_rising_spiral_spawn(u8 *owner) {
    s32 i;
    vu0_q low = vu0_xy_const(0, 0);
    vu0_q high = vu0_z_const(0x3F800000);
    vu0_q up = vu0_join(low, high);
    Spiral *slots = rising_marks;

    for (i = 0; i < 24; i++) {
        Spiral *slot = slots;

        slot += i;
        if (slot->owner == 0) {
            f32 speed;
            vu0_q position, raised, side;

            slot->owner = owner;
            slot->spin = rand_angle();
            speed = rand_range_signed(1200.0f, 1400.0f);
            to_radians(&speed);
            per_frame(&speed);
            slot->speed = speed;
            slot->life = 0x25;
            slot->scale = rand_range(0.3f, 0.4f);
            copy_to(&position, (vu0_q *)(owner + 0x10));
            raised = position;
            add_xyz(&raised, &raised, &up);
            side = vu0_cross_xyz(position, raised, position);
            slot->dir = vu0_resize_copy(side, slot->scale);
            break;
        }
    }
}
