#include "common.h"
#include "names/pal/levels.h"
s32 spawn_wave_is_finished(void *object);
s32 encounter_wave_is_cleared(void *extension, void *object);
/* Walks the list kept in the object's variables and returns the fraction of passed checks, two
   per node, from 0 to 1. An empty list gives 1. */
f32 encounter_moby_get_progress(void *object)
{
    f32 result;
    s32 passed;
    s32 checks;
    void *vars;
    void *node;

    passed = 0;
    vars = *(void **)((u8 *)object + 0xAC);
    node = *(void **)((u8 *)vars + 0x3F0);
    checks = 0;
    if (node != NULL) {
        do {
            checks = (s32)((u32)checks + 2U);
            if (spawn_wave_is_finished(node) != 0) {
                passed = (s32)((u32)passed + 1U);
            }
            if (encounter_wave_is_cleared(vars, node) != 0) {
                passed = (s32)((u32)passed + 1U);
            }
            node = *(void **)((u8 *)node + 0x1AC);
        } while (node != NULL);
    }
    if (checks != 0) {
        result = (f32)passed / (f32)checks;
    } else {
        result = 1.0f;
    }
    return result;
}
