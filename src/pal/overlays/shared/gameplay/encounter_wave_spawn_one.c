#include "pal/spawn_slot.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef void (*Hook)(u8 *, s32, s32);

typedef struct Spawner {
    u8 pad0[0x50];
    SpawnSlot slots[8];
    u8 pad170[8];
    s32 f178;
} Spawner;

extern s32 spawn_wave_entry_is_spent(const void *, s32);
extern s32 text_id_remap(s32);
extern void *class_vtable_get(s32, s32, s32);

/* Spawns one member of a wave at a given position and rotation into the first slot with room,
   then runs the new moby's class callback for it. */
void encounter_wave_spawn_one(u8 *encounter, Spawner *spawner, vu0_q position, SpawnRotation rotation, s32 arg4, s32 arg5)
{
    s32 i;
    s32 slot = -1;
    u8 *obj;
    Hook *h;

    for (i = 0; slot == -1 && i < 8; i++) {
        if (spawn_wave_entry_is_spent(spawner, i) == 0) {
            slot = i;
        }
    }
    if (slot == -1) {
        return;
    }
    obj = spawn_wave_create_moby(position, rotation, &spawner->slots[slot], (u8 *)spawner, encounter);
    if (obj == NULL || obj[0x20] == 0xFE || obj[0x20] == 0xFD) {
        return;
    }
    spawner->f178 |= 1 << slot;
    h = class_vtable_get(text_id_remap(*(s16 *)(obj + 0xBC)), 0xD, 4);
    if (h != NULL && *h != NULL) {
        (*h)(obj, arg4, arg5);
    }
}
