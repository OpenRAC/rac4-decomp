#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_array;
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 trigger_area_test(void *);
extern s32 encounter_wave_is_cleared(s32, void *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_switch_is_satisfied(void *);
extern s32 moby_group_switches_are_satisfied(s32);

// Check that all slot groups of the object's +0xAC block are in a ready state.
s32 trigger_conditions_met(u8 *object) {
    u8 *block = *(u8 **)(object + 0xAC);
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        s32 id = ((s32 *)(block + 0x10))[i];
        j = 0;
        if (id == -1 || moby_switch_is_satisfied(moby_array + (id << 8))) {
            j = 1;
        }
        if (!(u8)j) return 0;
    }
    for (j = 0; j < 2; j++) {
        if (!moby_group_switches_are_satisfied(((s32 *)(block + 0x18))[j])) return 0;
    }
    for (i = 0; i < 2; i++) {
        s32 id = ((s32 *)(block + 0x20))[i];
        u8 *other;
        void *cb;
        if (id == -1) continue;
        other = moby_array + (id << 8);
        cb = func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0xE, 0x1C);
        if (other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD) continue;
        if (cb != 0 && ((s32 (*)(void *))((void **)cb)[1])(other)) continue;
        if (*(s16 *)(other + 0xBC) != 0x2112) return 0;
        if (!encounter_wave_is_cleared(*(s32 *)(*(u8 **)(other + 0xAC) + 0x1B0), *(u8 **)(other + 0xAC))) return 0;
    }
    for (j = 0; j < 2; j++) {
        if (moby_group_count(((s32 *)(block + 0x28))[j], -1, 0)) return 0;
    }
    return trigger_area_test(object) != 0;
}
