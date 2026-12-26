#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005C8CF0(s16);
extern void *func_L00_005DEBD0(s32, s32, s32);

/* Counts the squad members of the given class (any when -1) whose class hook record has its
   value at +0x4E equal to the word at +0x1B8 of the wave. */
s32 spawn_wave_count_members(u8 *wave, s32 class_id) {
    u8 *squad;
    void *(**cb)(void *);
    void *(*fn)(void *);
    void *res;
    s32 count;
    s32 i;

    if (wave == 0) {
        return 0;
    }
    squad = *(u8 **)(wave + 0x1B0);
    if (squad == 0) {
        return 0;
    }
    i = 0;
    count = 0;
    if (*(s32 *)(squad + 0x110) > 0) {
        do {
            u8 **slot = (u8 **)(squad + 0xD0) + i;
            if (*slot != 0) {
                if (class_id == -1 || func_L00_005C8CF0(*(s16 *)(*slot + 0xBC)) == class_id) {
                    cb = func_L00_005DEBD0(func_L00_005C8CF0(*(s16 *)(*slot + 0xBC)), 0xE, 0x1C);
                    if (cb != 0) {
                        fn = *cb;
                        if (fn != 0) {
                            res = fn(*slot);
                            if (res != 0) {
                                s32 m = count + 1;
                                if (((*(s16 *)((u8 *)res + 0x4E)) ^ *(s32 *)(wave + 0x1B8)) == 0) {
                                    count = m;
                                }
                            }
                        }
                    }
                }
            }
            i++;
        } while (i < *(s32 *)(squad + 0x110));
    }
    return count;
}
