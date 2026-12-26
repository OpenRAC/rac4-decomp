/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    u16 cls;
} Moby;

typedef struct {
    u8 pad0[0x54];
    f32 damage;
    f32 damage_radius;
    s32 damage_flags;
} ShatterExplosionDesc;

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

/* Hurts everything around the object with the values of its shot. */
void shatter_explosion_apply_damage_simple(Moby *moby, ShatterExplosionDesc *shot) {
    DamageRecord record;

    record.moby = moby;
    record.direction = D_002212B0;
    record.flags = shot->damage_flags;
    record.damage = shot->damage;
    record.active = 1;
    record.direction = unit_of(record.direction);
    record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
    record.b18 = 3;
    record.b19 = 2;
    record.source_class = moby->cls;
    coll_sphere_mobys(&moby->position, shot->damage_radius, 0, 0, &record);
}
