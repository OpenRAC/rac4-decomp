/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x48];
    f32 growth_rate;
    u8 pad4C[4];
    f32 growth_slowdown;
    f32 full_size;
    u8 pad58[8];
    f32 damage;
    u8 pad64[4];
    s32 kind;
    void *owner;
    u8 pad70[0x10];
    vu0_q drift;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} BubbleMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    BubbleMobyClass *class_data;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *pvars;
} Moby;

extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void *bubble_spawn(void *, vu0_q, vu0_q, vu0_q, s32, s32, f32, f32);
extern void bubble_set_up_axis(Moby *, vu0_q, s32);

static __inline__ vu0_q reversed(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0xBF800000));
}

/* Sends a smaller copy of the bubble out of the side it points away from, turns it about and halves it. */
static __inline__ void split(Moby *self) {
    Vars *vars = self->pvars;
    register vu0_q way __asm__("$7") = vars->drift; /* FAKEMATCH: a pin; the scheduler issues the call's copy to $7 before the copy for the product, so the allocator loads the vector into a VF register. */
    f32 size;

    bubble_spawn(vars->owner, self->position, reversed(vu0_scale_xyz(way, vu0_const_x(0x3C888889))), way, vars->kind, 100, self->scale / self->class_data->scale * 0.65f, vars->damage);
    bubble_set_up_axis(self, reversed(vars->drift), 1);
    size = self->scale * 0.5f;
    vars->growth_rate = 0.95f;
    vars->full_size = size;
    if (size / self->class_data->scale < 0.85f) {
        moby_set_state(self, 5, -1);
    } else if (self->state != 6) {
        moby_set_state(self, 6, -1);
    }
}

/* Grows a bubble by a rate that falls to 1; then it splits off a smaller one, turns about and shrinks to half its size,
   and changes state by how large it is against its model. */
void bubble_grow_and_split(Moby *self) {
    Vars *vars = self->pvars;

    if (self->scale < vars->full_size) {
        vars->growth_rate = rand_range(1.0025f, 1.0032f);
        vars->growth_slowdown = rand_range(0.00001f, 0.000025f);
        self->scale = vars->full_size;
    } else {
        self->scale = self->scale * vars->growth_rate;
        if (vars->growth_rate > 1.0f) {
            vars->growth_rate -= vars->growth_slowdown;
            vars->growth_rate = vars->growth_rate < 1.0f ? 1.0f : vars->growth_rate;
        }
        if (vars->growth_rate == 1.0f) {
            split(self);
        }
    }
}
