#include "common.h"
#include "names/levels.h"

typedef void *(*Type2)(void *);

typedef struct {
    u8 pad[0xD0];
    u8 *items[16];
    s32 count;
} Encounter;

extern s32 func_L00_005C8CF0(s16);
extern Type2 *func_L00_005DEBD0(s32, s32, s32);
extern s32 spawn_wave_is_finished(void *);

/* Returns 1 when the wave is complete and no moby on the encounter's member list still carries
   the wave's id. */
s32 encounter_wave_is_cleared(Encounter *encounter, u8 *wave) {
    s32 i;
    Type2 *query;
    u8 *record;

    if (wave == 0) {
        return 0;
    }
    if (encounter == 0) {
        return 0;
    }
    if (spawn_wave_is_finished(wave) == 0) {
        return 0;
    }
    for (i = 0; i < encounter->count; i++) {
        if (encounter->items[i] == 0) continue;
        query = func_L00_005DEBD0(func_L00_005C8CF0(*(s16 *)(encounter->items[i] + 0xBC)), 0xE, 0x1C);
        if (query == 0) continue;
        if (*query == 0) continue;
        record = (*query)(encounter->items[i]);
        if (record == 0) continue;
        if (*(s16 *)(record + 0x4E) == *(s32 *)(wave + 0x1B8)) {
            return 0;
        }
    }
    return 1;
}
