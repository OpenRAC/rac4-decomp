#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0xE];
    u8 fE;
    u8 fF;
} Inner;

typedef struct Moby {
    char pad0[0xAC];
    Inner *fAC;
} Moby;

extern void func_L01_00626818(void *a, s32 b);

/* Clears the two bytes at +0xE and +0xF of the object's pvars, then calls func_L01_00626818 on
   the object with 1. */
void aimed_mount_release_target(Moby *moby) {
    Inner *vars = moby->fAC;
    vars->fE = 0;
    vars->fF = 0;
    func_L01_00626818(moby, 1);
}
