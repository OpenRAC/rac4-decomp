#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Hero;

typedef struct {
    vu0_q rows[3];
    struct {
        f32 x, y, z, w;
    } position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xA0];
    s32 fA0;
    s32 fA4;
} Data;

typedef struct {
    u8 pad00[0xAC];
    Data *data;
} Moby;

extern Hero *func_00510BE8(s32);
extern s32 D_0021E694;
extern s32 D_0021E698;
extern Cuboid *D_00222BA0;


/* The height of one of the level's points. */
static __inline__ f32 height(s32 i) {
    const Cuboid *point = &D_00222BA0[i];

    return point->position.z;
}

/* In one game mode, returns whether both players are on the same side of the height halfway between
   two of the level's points. */
s32 func_L05_003E4370(Moby *moby) {
    f32 middle;
    Hero *p0;
    Hero *p1;
    u8 first;
    s32 second;
    s32 same;
    Data *data;

    if (D_0021E694 != 0 || D_0021E698 != 1) {
        return 0;
    }
    data = moby->data;
    middle = (height(data->fA0) + height(data->fA4)) * 0.5f;
    p0 = func_00510BE8(0);
    p1 = func_00510BE8(1);
    first = middle < vu0_lane_z(p0->position);
    second = middle < vu0_lane_z(p1->position);
    same = first != 0;
    if (second) {
        return same;
    }
    return !same;
}
