#include "common.h"
#include "names/levels.h"


extern void func_00502250(void *o, u8 state, s32 type);

typedef struct {
    u8 f00[0x20];
    u8 state;
    u8 f21[0x8B];
    u32 pvars;
} Moby;

/* Retargets the object to state 3 (type -1) unless it has no target or is idle / in state 3 or 4. */
void team_barrier_deactivate(Moby *arg0) {
    if (arg0->pvars != 0) {
        u8 temp_v1 = arg0->state;
        if (temp_v1 != 0 && temp_v1 != 3 && temp_v1 != 4) {
            func_00502250(arg0, 3, -1);
        }
    }
}
