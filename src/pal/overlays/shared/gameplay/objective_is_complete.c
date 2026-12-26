#include "common.h"
#include "names/pal/levels.h"
extern s32 spawn_wave_is_finished(void *object);
extern s64 spawn_wave_count_members(void *object, s32 kind);
s32 objective_is_complete(void *object);
/* Returns 1 when the objective's condition check passes and no object is still counted against
   it, otherwise 0. */
s32 objective_is_complete(void *object)
{
    void *entry;
    void *current;
    s32 result;
    s32 empty;
    s32 ready;
    result = 0;
    entry = *(void **)((u8 *)object + 0xAC);
    current = entry;
    ready = spawn_wave_is_finished(current);
    current = entry;
    if (ready != 0) {
        empty = spawn_wave_count_members(current, -1) == 0;
        result = empty;
    }
    empty = result;
    return empty;
}
