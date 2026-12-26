/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x64];
    s32 damage_flags;
    f32 damage_radius;
    u8 pad6C[4];
    void *owner;
    s32 ignored_moby;
} ExplosionVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    ExplosionVars *vars;
    u8 padB0[0xC];
    u16 cls;
} Moby;

typedef struct {
    vu0_q direction;
    void *moby;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 source_class;
    f32 damage;
    s32 active;
} DamageRecord;

extern vu0_q D_002212B0;
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, s32, DamageRecord *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Hurts everything around the object with the values it was given. */
void explosion_apply_area_damage(Moby *moby, f32 damage) {
    DamageRecord record;
    ExplosionVars *vars = moby->vars;

    record.moby = vars->owner;
    record.flags = vars->damage_flags;
    record.direction = D_002212B0;
    record.damage = damage;
    record.active = 1;
    record.direction = unit_of(record.direction);
    record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
    record.b18 = 3;
    record.b19 = 2;
    record.source_class = moby->cls;
    coll_sphere_mobys(&moby->position, vars->damage_radius, 0, vars->ignored_moby, &record);
}
