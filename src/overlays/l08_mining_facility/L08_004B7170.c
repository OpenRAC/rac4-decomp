#include "common.h"

enum { PART_COUNT = 6 };

typedef struct {
    s32 first;
    s32 second;
    u8 pad08[4];
    u32 activeMask;
    s32 part[PART_COUNT];
    u8 pad28[0x33C - 0x28];
    f32 initialZ;
    s32 index;
    s32 timer;
} MiningState;

typedef struct {
    u8 pad00[0x18];
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 opacity;
    u8 pad31;
    u16 drawDistance;
    u8 pad34[0x9C - 0x34];
    u32 flags;
    u8 padA0[0xAC - 0xA0];
    MiningState *data;
    u8 padB0[0x100 - 0xB0];
} Moby;

extern s32 D_0021E694, D_0021EA58, D_0021DE10;
extern int D_L08_00222694; /* Moby array base owned by L08_004CE5F0. */

static inline Moby *partTable(void)
{
    return (Moby *)D_L08_00222694;
}
extern u8 D_001F87F0[];
extern void func_00473A88(Moby *, s32, s32);

/* Sets up the object and its six parts once and picks its first state. The do { } while (0) keeps the height read
 * together with the draw distance. */
s32 func_L08_004B7170(Moby *obj)
{
    MiningState *data;
    s32 i;
    s32 unset;
    u16 distance;
    f32 height;

    if (D_0021E694 == 1) {
        obj->flags |= 1;
        return 1;
    }
    if (obj->state)
        return 0;
    data = obj->data;
    if (data == NULL)
        return 0;

    obj->opacity = 255;
    distance = obj->opacity;
    do {
        height = obj->z;
        obj->drawDistance = distance;
    } while (0);

    unset = -1;
    data->initialZ = height;
    data->index = unset;

    for (i = 0; i < PART_COUNT; i++) {
        u32 *mask = &data->activeMask;
        *mask |= 1U << i;
        partTable()[data->part[i]].opacity = obj->opacity;
        partTable()[data->part[i]].drawDistance = obj->drawDistance;
    }

    if (D_0021EA58 == 1 && !D_001F87F0[((D_0021DE10 - 1) % 20) * 0x304 + 0x15])
        data->timer = 300;

    if (data->first != -1)
        func_00473A88(obj, 1, unset);
    else if (data->second != -1)
        func_00473A88(obj, 3, unset);
    else
        func_00473A88(obj, 9, unset);
    return 1;
}
