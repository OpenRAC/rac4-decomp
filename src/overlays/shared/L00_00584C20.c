/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    u16 cls;
} Moby;

typedef struct {
    u8 pad0[0x54];
    f32 damage;
    f32 blast_radius;
    s32 damage_flags;
} Shot;

typedef struct {
    vu0_q direction;
    void *moby;
    s32 flags;
    u8 b18;
    u8 reaction;
    u16 source_class;
    f32 damage;
    s32 f20;
} DamageRecord;

extern vu0_q D_00222290;
extern s32 coll_test_sphere(vu0_q *, f32, s32, s32, DamageRecord *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Hurts everything around the object with the values of its shot. */
void func_L00_00584C20(Moby *moby, Shot *shot) {
    DamageRecord record;

    record.moby = moby;
    record.direction = D_00222290;
    record.flags = shot->damage_flags;
    record.damage = shot->damage;
    record.f20 = 1;
    record.direction = unit_of(record.direction);
    record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
    record.b18 = 3;
    record.reaction = 2;
    record.source_class = moby->cls;
    coll_test_sphere(&moby->position, shot->blast_radius, 0, 0, &record);
}
