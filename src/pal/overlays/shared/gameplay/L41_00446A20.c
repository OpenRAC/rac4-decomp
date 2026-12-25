#include "l41_spawn.h"

extern L41SpawnObject *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0047C2F0(L41SpawnObject *object, const void *source);
L41SpawnObject *func_L41_00446A20(L41SpawnPosition position, s32 value)
{
    L41SpawnObject *object = func_0046C1F0(0x261E, 0x80);
    L41SpawnState *state;

    if (object != NULL) {
        state = object->state;
        func_0047C2F0(object, NULL);
        func_L41_00445D70(object);
        object->position = position;
        state->value40 = value;
        state->value44 = 26.0f / 3.0f;
    }
    return object;
}
