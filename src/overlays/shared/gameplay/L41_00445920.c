/* cflags: -mno-split-addresses */
#include "l41_spawn.h"
#include "names/game.h"

extern L41SpawnObject *moby_spawn(s32 classId, s32 privateBytes);
extern void func_0047B9B8(void *object, void *owner);

/* Spawns the object and initializes its position and private state. */
L41SpawnObject *func_L41_00445920(L41SpawnPosition position, s32 value) {
    L41SpawnObject *object = moby_spawn(0x261E, 0x80);
    if (object != NULL) {
        L41SpawnState *state = object->state;

        func_0047B9B8(object, NULL);
        func_L41_00445D70(object);
        object->position = position;
        state->value40 = value;
        state->value44 = 10.0f;
    }
    return object;
}
