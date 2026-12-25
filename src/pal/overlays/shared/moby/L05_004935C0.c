/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern f32 func_00472EB8(f32, f32);
extern u8 D_00396BD0[];

/* Links two objects with a beam: if the pair is not already listed, takes the first free of 100
   entries, adds it to the list and gives it random values. */
void func_L05_004935C0(void *moby, s32 from, s32 to)
{
    s32 index;
    u8 *slot;
    u8 *entry;
    u8 *state = *(u8 **)((u8 *)moby + 0xAC);

    entry = *(u8 **)(state + 0x264);
    if (entry != NULL) {
scan:
        if (*(s32 *)(entry + 4) != from || *(s32 *)entry != to) {
            entry = *(u8 **)(entry + 8);
            if (entry == NULL) {
                goto allocate;
            }
            goto scan;
        }
    } else {
allocate:
        for (index = 0, slot = D_00396BD0; index < 100; index++, slot += 0x20) {
            if (*(s32 *)slot == 0) {
                *(u8 **)(slot + 8) = *(u8 **)(state + 0x264);
                *(u8 **)(state + 0x264) = slot;
                *(s32 *)slot = from;
                *(s32 *)(slot + 4) = to;
                *(s32 *)(slot + 0xC) = 0;
                *(f32 *)(slot + 0x10) = func_00472EB8(0.0f, 1.0f);
                *(f32 *)(slot + 0x14) = func_00472EB8(0.0f, 1.0f);
                return;
            }
        }
    }
}
