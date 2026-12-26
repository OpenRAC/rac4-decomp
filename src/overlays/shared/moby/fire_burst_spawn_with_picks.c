#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_005DD000(s32, s32);
extern s32 func_L00_005E60A0(s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

typedef int u128 __attribute__((mode(TI)));

/* Spawns a moby of class 0x1CD7 at the first listed moby and records up to 15 of the listed
   mobys, each picked with the given percent chance. Returns it, or 0 when there is nothing to
   list or no moby is free. */
u8 *fire_burst_spawn_with_picks(s32 list_count, s32 **list, s32 percent_chance, s32 b, s32 c, f32 f0, f32 f1) {
    u8 *moby;
    u8 *vars;
    s32 i;
    s32 ff;
    moby = func_L00_005DD000(0x1CD7, 0x50);
    if (moby == 0) return 0;
    if (list_count == 0 || list == 0 || *list == 0) return 0;
    vars = *(u8 **)(moby + 0xAC);
    i = 0;
    *(u128 *)(moby + 0x10) = *(u128 *)((u8 *)*list + 0x10);
    ff = 0xFF;
    *(s16 *)(moby + 0x32) = ff;
    moby[0x30] = ff;
    *(f32 *)(vars + 0x40) = f0;
    vars[0x48] = b;
    vars[0x49] = c;
    *(f32 *)(vars + 0x44) = f1;
    vars[0x4A] = 0;
    vars[0x4B] = 0;
    if (list_count > 0) {
        do {
            if (*list != 0 && func_L00_005E60A0(0x64) < percent_chance) {
                s32 picked_count;
                *(s32 **)((u32)vars + (*(s16 *)(vars + 0x3C) << 2)) = *list;
                picked_count = *(u16 *)(vars + 0x3C) + 1;
                *(s16 *)(vars + 0x3C) = picked_count;
                if (!((s16)picked_count < 0xF)) break;
            }
            i++;
            list++;
        } while (i < list_count);
    }
    moby_set_state_level(moby, 0, -1);
    return moby;
}
