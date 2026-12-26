/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 p0[0x34];
    u16 flags;
    u8 p36[0x86];
    u16 id;
    u8 pBE[2];
    vu0_q facing;
    u8 pD0[0x28];
    f32 yaw;
} Object;

typedef struct {
    u8 p0[0x18];
    u8 first;
    u8 second;
    u16 id;
    u8 p1C[0x14];
} Damage;

extern void damage_record_init(Damage *, Object *, s32, f32, vu0_q);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, Object *, Damage *);

/* Damages everything within radius of a position, pushing it along the object's facing (mode flag
   0x100) or yaw, and returns the collision result. */
s32 moby_damage_sphere(Object *object, vu0_q position, s32 flags, f32 radius, f32 damage, f32 strength,
                  s32 first, s32 second, s32 mask)
{
    vu0_q push;
    s32 vf15;

    if (object->flags & 0x100) {
        push = vu0_add_xyz(vu0_resize_at(&object->facing, 0.25f), object->facing);
    } else {
        f32 pair[2];

        vu0_sin_cos(object->yaw, pair, vf15);
        push = vu0_set_xyz(push, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
        push = vu0_set_z(push, vu0_const_x(0x3F800000));
    }
    push = vu0_scale_xyz(push, vu0_float_x(strength));
    push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
    {
        Damage info;

        damage_record_init(&info, object, flags, damage, push);
        info.first = first;
        info.second = second;
        info.id = object->id;
        return coll_sphere_mobys(&position, radius, mask, object, &info);
    }
}
