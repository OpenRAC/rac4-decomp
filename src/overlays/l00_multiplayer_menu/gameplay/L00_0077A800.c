#include "common.h"

typedef void (*Func1)(s32, s32);

extern s32 D_004EEB68[];
extern u8 *D_004EEB90[];

// Dispatch to the handler of entry index in table category when it is in range.
void func_L00_0077A800(u32 category, s32 index, s32 arg2, s32 arg3) {
    u8 *tab;

    if (category < 9) {
        tab = D_004EEB90[category];
        if (index < D_004EEB68[category]) {
            (*(Func1 *)(tab + index * 12 + 4))(arg2, arg3);
        }
    }
}
