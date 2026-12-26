#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct Moby { u8 pad0[0xBC]; s16 class_id; u8 pad1[0x100 - 0xBE]; } Moby;
extern Moby *moby_array;
extern Moby *moby_array_last;
extern s32 swingshot_targets[];
extern s32 grapple_targets[];
extern s32 D_002447C0[];
extern s32 D_00244840[];
/* Empties four 32-entry lists, then records every moby of class 0x19C4 in the first and of class
   0x2F6 in the second. */
void moby_collect_classes_19c4_2f6(void) {
    s32 i;
    Moby *moby;
    s32 count_19c4;
    s32 count_2f6;
    for (i = 0x1F; i >= 0; i--) {
        swingshot_targets[i] = 0;
    }
    for (i = 0x1F; i >= 0; i--) {
        grapple_targets[i] = 0;
    }
    for (i = 0x1F; i >= 0; i--) {
        D_002447C0[i] = 0;
    }
    for (i = 0x1F; i >= 0; i--) {
        D_00244840[i] = 0;
    }
    moby = moby_array;
    count_19c4 = 0;
    count_2f6 = 0;
    for (; moby < moby_array_last; moby++) {
        if (moby->class_id == 0x19C4) {
            swingshot_targets[count_19c4++] = (s32)moby;
        } else if (moby->class_id == 0x2F6) {
            grapple_targets[count_2f6++] = (s32)moby;
        }
    }
}
