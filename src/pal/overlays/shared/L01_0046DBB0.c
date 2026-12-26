/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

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
    u8 pad0[0xD0];
    vu0_q axis;
} Body;

typedef struct {
    u8 pad0[0x18];
    Body *body;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern Spiral area_fx_spirals[];
extern f32 rand_angle_pal(void);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);

/* v made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Take a free slot of the rising spirals for the owner and give it a random turn and a side offset. */
void func_L01_0046DBB0__pal(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;
    Spiral *slots = area_fx_spirals;

    i = 0;
    do {
        Spiral *slot = &slots[i];

        if (slot->owner == 0) {
            vu0_q pos, end, cross;

            slot->owner = moby;
            slot->spin = rand_angle_pal();
            slot->speed = rand_range_signed_pal(1200.0f, 1400.0f) * 0.017453292f * 0.020000001f;
            slot->life = 0x1F;
            slot->scale = rand_range_pal(0.3f, 0.4f);
            end = unit_of(vars->body->axis);
            pos = moby->pos;
            end = vu0_add_xyz(pos, end);
            cross = vu0_cross_xyz(pos, end, pos);
            slot->dir = vu0_resize_copy(cross, slot->scale);
            break;
        }
        i++;
    } while (i < 12);
}
