#include "l41_spawn.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern L41SpawnObject *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_copy_placement(L41SpawnObject *object, const void *source);
L41SpawnObject *moby_group_spawn(L41SpawnPosition position, s32 value)
{
    L41SpawnObject *object = moby_spawn_pal(0x261E, 0x80);
    L41SpawnState *state;

    if (object != NULL) {
        state = object->state;
        moby_copy_placement(object, NULL);
        moby_group_clear_members(object);
        object->position = position;
        state->value40 = value;
        state->value44 = 26.0f / 3.0f;
    }
    return object;
}
