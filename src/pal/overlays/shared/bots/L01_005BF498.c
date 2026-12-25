#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u128 f10;
    u128 f20;
    s32 f30;
    s32 f34;
    f32 radius_squared;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    f32 f44;
} Type1;

extern void nav_point_locate(u8 *arg0, u8 *arg1);
extern u16 func_0048EC60(void *arg0);

// Initialise the record: fill f10 from point, keep a copy in f20, store point in f0, and set the scalars from the arguments.
void func_L01_005BF498(Type1 *record, u128 *point, s32 arg2, f32 radius, f32 arg4) {
    u8 *temp = (u8 *)&record->f10;

    nav_point_locate(temp, (u8 *)point);
    record->f34 = arg2;
    record->f44 = arg4;
    record->radius_squared = radius * radius;
    record->f0 = *point;
    record->f20 = record->f10;
    record->f30 = 0;
    record->f3C = 0;
    record->f3E = func_0048EC60(temp);
    record->f42 = -1;
    record->f40 = -1;
}
