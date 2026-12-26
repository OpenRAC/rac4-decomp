/* cflags: -mno-split-addresses */
#include "l41_spawn.h"
#include "names/game.h"
#include "names/levels.h"

extern L41SpawnObject *moby_spawn(s32 classId, s32 privateBytes);
extern void moby_copy_placement(void *object, void *owner);

/* Spawns the object and initializes its position and private state. */
L41SpawnObject *moby_group_spawn(L41SpawnPosition position, s32 value) {
    L41SpawnObject *object = moby_spawn(0x261E, 0x80);
    if (object != NULL) {
        L41SpawnState *state = object->state;

        moby_copy_placement(object, NULL);
        moby_group_clear_members(object);
        object->position = position;
        state->value40 = value;
        state->value44 = 10.0f;
    }
    return object;
}
