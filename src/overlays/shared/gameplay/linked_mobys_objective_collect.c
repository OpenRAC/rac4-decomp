/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u32 moby_array_short;
extern u32 moby_array_end_short;
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_00585D88(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Adds each entry from `moby_array_short` up to `moby_array_end_short` that passes the func_L00_005DEBD0 test to the list at +0x6C, then runs two calls. */
void linked_mobys_objective_collect(u8 *arg0)
{
    u8 *obj;
    u32 list;
    u32 cur;
    u32 lim;
    s32 n;

    obj = *(u8 **)(arg0 + 0xAC);
    *(s32 *)(obj + 0x8C) = 0;
    list = (u32)(obj + 0x6C);
    cur = moby_array_short;
    if (cur < moby_array_end_short) {
        for (;;) {
            if (func_L00_005DEBD0(*(s16 *)(cur + 0xBC), 5, 0x10) != 0) {
                n = *(s32 *)(obj + 0x8C);
                *(u32 *)(list + (n << 2)) = cur;
                *(s32 *)(obj + 0x8C) = n + 1;
                lim = moby_array_end_short;
            } else {
                lim = moby_array_end_short;
            }
            cur += 0x100;
            if (!(cur < lim)) {
                break;
            }
        }
    }
    func_00585D88(arg0);
    moby_set_state_level(arg0, 1, -1);
}
