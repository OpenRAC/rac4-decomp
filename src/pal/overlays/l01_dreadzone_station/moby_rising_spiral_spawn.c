/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q direction;
    f32 spin;
    f32 speed;
    s32 life;
    void *owner;
    f32 length;
    u8 pad24[0xC];
} Spiral;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

extern Spiral rising_marks[];
extern f32 rand_angle_pal(void);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void add_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r = *a;

    r = vu0_add_xyz(r, *b);
    *out = r;
}

static __inline__ void cross_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r = *b;

    r = vu0_cross_xyz(r, *a, *b);
    *out = r;
}

static __inline__ void resize(vu0_q *out, const vu0_q *v, f32 length) {
    *out = vu0_resize_copy(*v, length);
}

static __inline__ void to_radians(f32 *angle) {
    *angle *= 0.017453292f;
}

static __inline__ void per_tick(f32 *speed) {
    *speed *= 0.020000001f;
}

static __inline__ void random_speed(f32 *out, f32 low, f32 high) {
    *out = rand_range_signed_pal(low, high);
}

static __inline__ void random_length(f32 *out, f32 low, f32 high) {
    *out = rand_range_pal(low, high);
}

static __inline__ s32 is_free(const Spiral *slot) {
    return slot->owner == 0;
}

/* Take a free slot of the rising spirals for the owner and give it a random turn and a side offset from the owner's place. */
void moby_rising_spiral_spawn(Moby *moby) {
    s32 i;
    vu0_q up = join(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
    Spiral *slots = rising_marks;

    for (i = 0; i < 24; i++) {
        Spiral *slot = &slots[i];

        if (is_free(slot)) {
            f32 speed, length;
            vu0_q position, end, side;

            slot->owner = moby;
            slot->spin = rand_angle_pal();
            random_speed(&speed, 1200.0f, 1400.0f);
            to_radians(&speed);
            per_tick(&speed);
            slot->speed = speed;
            slot->life = 31;
            random_length(&length, 0.3f, 0.4f);
            slot->length = length;
            position = moby->position;
            end = up;
            add_xyz(&end, &position, &end);
            cross_xyz(&side, &end, &position);
            resize(&slot->direction, &side, length);
            break;
        }
    }
}
