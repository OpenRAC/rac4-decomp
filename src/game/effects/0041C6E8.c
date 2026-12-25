/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    f32 f68;
    u8 pad6C[4];
    void *f70;
    s32 f74;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0xC];
    u16 cls;
} Moby;

typedef struct {
    vu0_q direction;
    void *moby;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 f20;
} Record;

extern vu0_q D_002212B0;
extern s32 func_00443A38(vu0_q *, f32, s32, s32, Record *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Hurts everything around the object with the values it was given. */
void func_0041C6E8(Moby *moby, f32 damage) {
    Record record;
    Vars *vars = moby->vars;

    record.moby = vars->f70;
    record.flags = vars->f64;
    record.direction = D_002212B0;
    record.f1C = damage;
    record.f20 = 1;
    record.direction = unit_of(record.direction);
    record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
    record.b18 = 3;
    record.b19 = 2;
    record.h1A = moby->cls;
    func_00443A38(&moby->position, vars->f68, 0, vars->f74, &record);
}
