#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_005C8CF0(s32);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 spawn_wave_entry_is_spent(void *, s32);
extern u8 *spawn_wave_create_moby(u128 arg0, void *arg1, void *arg2, u8 *arg3, u8 *arg4);

/* Spawns one member of a wave at a given position and rotation into the first slot with room,
   then runs the new moby's class callback for it. */
void encounter_wave_spawn_one(u8 *encounter, u8 *wave, u128 position, u128 *rotation, void *arg4, void *arg5) {
    u128 local;
    u128 *p = &local;
    s32 slot_index;
    s32 i;
    u8 *moby;
    void *cb;
    s32 fn;
    s32 offset;

    *p = *rotation;
    slot_index = -1;
    i = 0;
    do {
        if (spawn_wave_entry_is_spent(wave, i) == 0) {
            slot_index = i;
        }
        i++;
        if (slot_index != -1) {
            break;
        }
    } while (i < 8);
    if (slot_index == -1) {
        return;
    }
    offset = slot_index * 0x24 + 0x50;
    moby = spawn_wave_create_moby(position, p, wave + offset, wave, encounter);
    if (moby == 0) {
        return;
    }
    if (moby[0x20] == 0xFE) {
        return;
    }
    if (moby[0x20] == 0xFD) {
        return;
    }
    *(s32 *)(wave + 0x178) |= 1 << slot_index;
    cb = func_L00_005DEBD0(func_L00_005C8CF0(*(s16 *)(moby + 0xBC)), 0xD, 4);
    if (cb == 0) {
        return;
    }
    fn = *(s32 *)cb;
    if (fn == 0) {
        return;
    }
    ((void (*)(void *, void *, void *))fn)(moby, arg4, arg5);
}
