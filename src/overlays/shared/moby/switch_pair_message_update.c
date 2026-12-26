#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern s32 moby_array;
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_005C9850(s32, s32, s32);

/* For the two mobys named in the vars, calls each one's class callback and shows message 0x331F
   when either returns nonzero. */
void switch_pair_message_update(u8 *moby) {
    u8 *vars;
    s32 first_index;
    s32 second_index;
    u8 *first;
    u8 *second;
    void *s0;
    void *s1;
    s32 (*fn)(void *);

    vars = *(u8 **)(moby + 0xAC);
    first_index = *(s32 *)vars;
    if (first_index == -1) {
        return;
    }
    second_index = *(s32 *)(vars + 4);
    if (second_index == -1) {
        return;
    }
    first = (u8 *)(moby_array + (first_index << 8));
    second = (u8 *)(moby_array + (second_index << 8));
    s0 = func_L00_005DEBD0(*(s16 *)(first + 0xBC), 0x14, 8);
    s1 = func_L00_005DEBD0(*(s16 *)(second + 0xBC), 0x14, 8);
    if ((s0 != 0 && (fn = *(s32 (**)(void *))((u8 *)s0 + 4)) != 0 && fn(first) != 0) ||
        (s1 != 0 && (fn = *(s32 (**)(void *))((u8 *)s1 + 4)) != 0 && fn(second) != 0)) {
        func_L00_005C9850(0x331F, 0x76A, 2);
    }
}
