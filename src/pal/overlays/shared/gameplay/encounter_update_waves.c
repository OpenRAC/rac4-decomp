#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 encounter_wave_is_cleared(void *, void *);
extern void moby_set_switch(void *, s32);
extern s32 spawn_wave_is_finished(void *);
extern s32 spawn_wave_overlaps_are_finished(void *);
extern s32 squad_condition_is_met(void *, void *);
extern s32 timer_tick_pal(void *);
extern void spawn_wave_update(void *, void *);
extern s32 func_L01_0056E200(void *, s32);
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
        if (wave[0x1DA] == 0 && *(s32 *)(wave + 0x1C8) != -1 && encounter_wave_is_cleared(encounter, wave) != 0) {
            moby_set_switch(moby_array + (*(s32 *)(wave + 0x1C8) << 8), -1);
            wave[0x1DA] = 1;
        }
        if (spawn_wave_is_finished(wave) != 0) {
            continue;
        }
        all_complete = 0;
        if (spawn_wave_overlaps_are_finished(wave) == 0) {
            continue;
        }
        if (wave[0x17C] == 0 && squad_condition_is_met(wave, encounter + 0xD0) == 0) {
            continue;
        }
        if (timer_tick_pal(wave + 0x19C) != 0) {
            spawn_wave_update(encounter, wave);
        }
    }
    if (encounter[0] != 0 && all_complete != 0) {
        for (wave = *(u8 **)(encounter + 0x3F0); wave != NULL; wave = *(u8 **)(wave + 0x1AC)) {
            s32 i;
            u8 *spawn_slot;
            *(s32 *)(wave + 0x178) = 0;
            for (i = 0, spawn_slot = wave + 0x53; i < 8; i++, spawn_slot += 0x24) {
                if (func_L01_0056E200(wave, i) != 0 && *(s32 *)(spawn_slot + 1) != -1) {
                    *(s32 *)(wave + 0x178) |= 1 << spawn_slot[0];
                }
            }
            wave[0x17C] = 0;
            *(s16 *)(wave + 0x1A2) = 0;
            *(s16 *)(wave + 0x17E) = 0;
            wave[0x1DB] = 0;
            *(s32 *)(wave + 0x19C) = *(f32 *)(wave + 0x198) * 50.0f;
        }
    }
}
