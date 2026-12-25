#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 field30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x67 - 0x36];
    u8 slot;
} Object;

extern u8 *moby_spawn(s32 classId, s32 privateSize);

static inline s32 outsideBounds(vu0_q v)
{
    return vec_x(v) < 2.0f || vec_x(v) > 1021.0f ||
        vec_y(v) < 2.0f || vec_y(v) > 1021.0f ||
        vec_z(v) < 2.0f || vec_z(v) > 1021.0f;
}

/* Spawn a class 0x3EF object, substituting (10, 10, 10, 0) for out-of-range positions. */
Object *class_3ef_spawn(const vu0_q *position, s32 slot)
{
    Object *object = (Object *)moby_spawn(0x3EF, 0x80);

    if (object != NULL) {
        u8 outside;

        object->field30 = 0xFF;
        object->flags |= 0x41;
        outside = outsideBounds(*position);
        if (outside) {
            u64 xy = vu0_pair_const(0x41200000, 0x41200000);
            u64 zw = vu0_pair_const(0x41200000, 0);

            object->position = vu0_pack(xy, zw);
        } else {
            object->position = *position;
        }
        object->slot = slot;
    }
    return object;
}
