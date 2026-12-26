/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q dir;
    f32 spin;
    f32 speed;
    s32 life;
    void *owner;
    f32 scale;
    u8 pad24[0xC];
} Spiral;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Body;

typedef struct {
    u8 pad0[0x2EF0];
    Body *body;
} Hero;

typedef struct {
    u8 pad0[0x1C];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Spiral hero_light_burst_spirals[];
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);

static __inline__ void add_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ void to_radians(f32 *angle) {
    *angle *= 0.017453292f;
}

/* Take a free slot of the rising spirals for the owner and give it a random turn and a side offset from the hero's object. */
void hero_light_burst_add_spiral(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;
    Spiral *slots = hero_light_burst_spirals;

    i = 0;
    do {
        Spiral *slot = &slots[i];

        if (slot->owner == 0) {
            vu0_q dir;
            f32 speed;
            vu0_q pos, end, cross;

            slot->owner = moby;
            slot->spin = rand_angle();
            speed = rand_range_signed(1200.0f, 1400.0f);
            to_radians(&speed);
            slot->speed = speed * 0.016666668f;
            slot->life = 0x25;
            slot->scale = rand_range(0.3f, 0.4f);
            up_vector_at(&vars->hero->body->pos, &dir, 0);
            pos = vars->hero->body->pos;
            end = dir;
            add_xyz(&end, &pos, &end);
            cross = vu0_cross_xyz(pos, end, pos);
            slot->dir = vu0_resize_copy(cross, slot->scale);
            break;
        }
        i++;
    } while (i < 12);
}
