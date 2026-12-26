#include "common.h"
#include "names/levels.h"
typedef struct ProgressMethods { f32 (*fn)(void *); } ProgressMethods;
typedef struct NodeVars { char _p[0xC]; void *core_moby; ProgressMethods *progress_methods; } NodeVars;
typedef struct Moby { char _p[0xAC]; NodeVars *fAC; } Moby;
/* Returns 1 when the linked object's progress callback reports 1.0 or more, else 0. */
s32 node_control_is_complete(Moby *moby) {
    s32 result = 0;
    NodeVars *pvars = moby->fAC;
    if (pvars) {
        if (pvars->progress_methods && pvars->core_moby) {
            if (pvars->progress_methods->fn(pvars->core_moby) >= 1.0f) result = 1;
        }
    }
    return result;
}
