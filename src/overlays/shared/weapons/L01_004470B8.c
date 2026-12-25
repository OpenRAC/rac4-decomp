/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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
    f32 f24;
} Info;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Info *f24;
    u8 pad28[0x70 - 0x28];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars *fAC;
} Moby;

extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void *func_L01_00446AE0(void *, vu0_q, vu0_q, vu0_q, s32, s32, f32, f32);
extern void func_L01_00446DF8(Moby *, vu0_q, s32);

static __inline__ vu0_q reversed(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0xBF800000));
}

/* Sends a smaller copy of the bubble out of the side it points away from, turns it about and halves it. */
static __inline__ void split(Moby *self) {
    Vars *vars = self->fAC;
    register vu0_q way __asm__("$7") = vars->drift; /* FAKEMATCH: a pin; the scheduler issues the call's copy to $7 before the copy for the product, so the allocator loads the vector into a VF register. */
    f32 size;

    func_L01_00446AE0(vars->owner, self->f10, reversed(vu0_scale_xyz(way, vu0_const_x(0x3C888889))), way, vars->kind, 100, self->f70 / self->f24->f24 * 0.65f, vars->damage);
    func_L01_00446DF8(self, reversed(vars->drift), 1);
    size = self->f70 * 0.5f;
    vars->growth_rate = 0.95f;
    vars->full_size = size;
    if (size / self->f24->f24 < 0.85f) {
        moby_set_state(self, 5, -1);
    } else if (self->f20 != 6) {
        moby_set_state(self, 6, -1);
    }
}

/* Grows a bubble by a rate that falls to 1; then it splits off a smaller one, turns about and shrinks to half its size,
   and changes state by how large it is against its model. */
void func_L01_004470B8(Moby *self) {
    Vars *vars = self->fAC;

    if (self->f70 < vars->full_size) {
        vars->growth_rate = rand_range(1.0025f, 1.0032f);
        vars->growth_slowdown = rand_range(0.00001f, 0.000025f);
        self->f70 = vars->full_size;
    } else {
        self->f70 = self->f70 * vars->growth_rate;
        if (vars->growth_rate > 1.0f) {
            vars->growth_rate -= vars->growth_slowdown;
            vars->growth_rate = vars->growth_rate < 1.0f ? 1.0f : vars->growth_rate;
        }
        if (vars->growth_rate == 1.0f) {
            split(self);
        }
    }
}
