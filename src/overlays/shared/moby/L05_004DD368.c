#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern void func_0055CD48(u8 *object);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 *moby_array_short;
extern u8 *D_222B2C;

/* Rebuilds the list in the moby's vars (at +0x6C, count at +0xEC) from every moby in the range
   whose class table callback accepts it, then enters state 1. */
void func_L05_004DD368(u8 *moby) {
    u8 *vars;
    u8 *other;
    u8 **list;
    void *class_table;
    s32 count;

    vars = *(u8 **)(moby + 0xAC);
    *(s32 *)(vars + 0xEC) = 0;
    list = (u8 **)(vars + 0x6C);
    for (other = moby_array_short; other < D_222B2C; other += 0x100) {
        class_table = func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0xC, 0x28);
        if (class_table != 0 && (*(s32 (**)(u8 *))((u8 *)class_table + 0x20))(other) != 0) {
            count = *(s32 *)(vars + 0xEC);
            *(u8 **)((u32)list + (count << 2)) = other;
            *(s32 *)(vars + 0xEC) = count + 1;
        }
    }
    func_0055CD48(moby);
    moby_set_state_level(moby, 1, -1);
}
