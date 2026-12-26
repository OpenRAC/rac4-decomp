#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005C8CF0(s32);
extern s32 spawn_wave_entry_is_spent(void *, s32);
extern s32 spawn_wave_entry_can_spawn(void *owner, s32 index);
extern s32 moby_pool_free_count(s32 arg0);

// Walk the eight 0x24-byte entries at +0x50; return 1 when one passes the id checks.
s32 spawn_wave_has_free_pool_slot(u8 *arg0) {
    u8 *owner;
    s32 i;
    u8 *e;

    owner = arg0;
    e = owner + 0x50;
    for (i = 0; i < 8; e += 0x24) {
        s16 id;

        if (spawn_wave_entry_is_spent(owner, i) != 0) {
            i++;
            continue;
        }
        if (spawn_wave_entry_can_spawn(owner, i) == 0) {
            i++;
            continue;
        }
        id = *(s16 *)e;
        if ((id == 0x253B) ? moby_pool_free_count(0x99C) : moby_pool_free_count(func_L00_005C8CF0(id))) {
            return 1;
        }
        i++;
    }
    return 0;
}
