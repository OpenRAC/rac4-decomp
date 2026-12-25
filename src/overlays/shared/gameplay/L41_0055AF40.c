#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8[5];
    s32 f1C;
    s32 f20;
    s32 f24[4];
} Type1;

extern void func_L00_00638070(s32 **a, s32 **b);
extern s8 D_00310178[];
extern Type1 D_00310190[];

/* Picks slot 0 or 1 by matching the argument against two values, then starts that slot's record
   with the given index and value and clears its word at +4. */
void func_L41_0055AF40(s32 slot_key, s32 index, s32 value) {
    s32 *ptrs[2];

    func_L00_00638070(&ptrs[0], &ptrs[1]);
    if (*ptrs[0] == slot_key) {
        slot_key = 0;
    } else if (*ptrs[1] == slot_key) {
        slot_key = 1;
    }
    D_00310178[0] = 1;
    D_00310190[slot_key].f1C = index;
    D_00310190[slot_key].f20 = -1;
    D_00310190[slot_key].f24[index] = value;
    D_00310190[slot_key].f4 = 0;
}
