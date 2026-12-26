#include "common.h"
#include "names/levels.h"

extern s32 spawn_wave_count_members(u8 *arg0, s32 arg1);
extern s32 spawn_wave_is_finished(void *);

/* Returns 1 when the objective's condition check passes and no object is still counted against
   it, otherwise 0. */
s64 objective_is_complete(u8 *moby) {
    u8 *vars;
    s64 complete;

    complete = 0;
    vars = *(u8 **)(moby + 0xAC);
    if (spawn_wave_is_finished(vars) != 0) {
        s32 t = (spawn_wave_count_members(vars, -1) == 0);
        complete = t;
    }
    return complete;
}
