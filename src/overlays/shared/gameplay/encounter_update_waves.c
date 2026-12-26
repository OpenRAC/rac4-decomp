#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_0056D480(void *, void *);
extern void func_0056E630(void *, s32);
extern s32 func_0056B748(void *);
extern s32 func_0056D560(void *);
extern s32 func_00569478(void *, void *);
extern s32 func_0055D148(void *);
extern void func_0056C878(void *, void *);
extern s32 func_0056B640(void *, s32);
extern u8 *moby_array;

/* Per-frame update of an encounter's waves: flips a wave's trigger moby once the wave is
   cleared, spawns the waves whose conditions and delay allow it, and, for a looping encounter
   with every wave complete, resets them all. */
void encounter_update_waves(u8 *encounter) {
    u8 *wave;
    s32 all_complete = 1;

    if (encounter == NULL) {
        return;
    }
    for (wave = *(u8 **)(encounter + 0x3F0); wave != NULL; wave = *(u8 **)(wave + 0x1AC)) {
        if (wave[0x1DA] == 0 && *(s32 *)(wave + 0x1C8) != -1 && func_0056D480(encounter, wave) != 0) {
            func_0056E630(moby_array + (*(s32 *)(wave + 0x1C8) << 8), -1);
            wave[0x1DA] = 1;
        }
        if (func_0056B748(wave) != 0) {
            continue;
        }
        all_complete = 0;
        if (func_0056D560(wave) == 0) {
            continue;
        }
        if (wave[0x17C] == 0 && func_00569478(wave, encounter + 0xD0) == 0) {
            continue;
        }
        if (func_0055D148(wave + 0x19C) != 0) {
            func_0056C878(encounter, wave);
        }
    }
    if (encounter[0] != 0 && all_complete != 0) {
        for (wave = *(u8 **)(encounter + 0x3F0); wave != NULL; wave = *(u8 **)(wave + 0x1AC)) {
            s32 i;
            u8 *spawn_slot;
            *(s32 *)(wave + 0x178) = 0;
            for (i = 0, spawn_slot = wave + 0x53; i < 8; i++, spawn_slot += 0x24) {
                if (func_0056B640(wave, i) != 0 && *(s32 *)(spawn_slot + 1) != -1) {
                    *(s32 *)(wave + 0x178) |= 1 << spawn_slot[0];
                }
            }
            wave[0x17C] = 0;
            *(s16 *)(wave + 0x1A2) = 0;
            *(s16 *)(wave + 0x17E) = 0;
            wave[0x1DB] = 0;
            *(s32 *)(wave + 0x19C) = *(f32 *)(wave + 0x198) * 60.0f;
        }
    }
}
