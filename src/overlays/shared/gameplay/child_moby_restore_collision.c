#include "common.h"
#include "names/levels.h"

// Reset +0x98 of the moby at pvar+0x30 to the value +0x10 of its class.

typedef struct MobyClass {
    char _p0[0x10];
    s32 collision;
} MobyClass;

typedef struct Moby {
    char _p0[0x24];
    MobyClass *class_data;
    char _p28[0x98 - 0x28];
    s32 collision;
    char _p9C[0xAC - 0x9C];
    struct Type2 *pvars;
} Moby;

typedef struct Type2 {
    char _p0[0x30];
    Moby *child_moby;
} Type2;

/* Restores the collision of the moby held at pvar +0x30 from its class. */
void child_moby_restore_collision(Moby *moby) {
    Type2 *pvars = moby->pvars;

    if (pvars != 0 && pvars->child_moby != 0) {
        pvars->child_moby->collision = pvars->child_moby->class_data->collision;
    }
}
