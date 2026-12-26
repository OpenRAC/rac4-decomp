#include "common.h"
#include "names/pal/level_04.h"

typedef struct {
    u8 pad0[0x24C];
    s32 f24C;
    u8 pad250[0x470 - 0x250];
} ViewCamera;

extern ViewCamera view_cameras_short[];

typedef struct {
    u8 pad0[0x94];
    s32 view_index;
} Moby;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} ArgFC88;

/* Returns 0 when arg->f86 is 0x13, else whether `view_cameras_short`[obj->f94].f24C is 0x1D. */
s32 func_L04_004DFC88(Moby *obj, ArgFC88 *arg)
{
    if (arg->f86 == 0x13) {
        return 0;
    }
    return (view_cameras_short + obj->view_index)->f24C == 0x1D;
}
