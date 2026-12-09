/* SIZE ours 296 / disc 300.
 * Delayed entry initialization fixes the saved-register assignment. Entry
 * addressing, the final early exit and the VU0 call setup still differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L41_003DF780 nonmatching/shared/func_L41_003DF780.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 f0[0x10];
    vu0_q position;
    u8 f20[0x8C];
    u8 *state;
    u8 fB0[0xC];
    s16 classId;
} Type1;

extern u8 *D_00222794[];
extern void *func_00510BE8(s32);
extern s32 func_L41_003E06E8(Type1 *, void *);
extern s32 func_L00_006EBFC0(void *, s32);
extern void func_L41_003DF440(Type1 *, s32, const vu0_q *, s32, s32, f32);

void func_L41_003DF780(s32 index, void *target, Type1 *object) {
    u8 *state;
    u8 *player;
    u8 *entry;
    s32 result;
    s32 entryIndex;
    vu0_q position;

    if (object == NULL || object->classId != 0x10C3) {
        return;
    }
    state = object->state;
    player = func_00510BE8(index);
    if (player == NULL || target == NULL) {
        return;
    }
    entryIndex = *(s32 *)(state + 0x1C);
    entry = NULL;
    if (entryIndex >= 0) {
        entry = D_00222794[0] + entryIndex * 0x100;
    }
    result = func_L41_003E06E8(object, target);
    if (func_L00_006EBFC0(object, *(s32 *)(player + 0x2F10)) != 0 ||
        *(s32 *)(player + 0x25CC) == 0x66 || result == -1) {
        return;
    }
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "qmtc2 %2, $vf2\n\t"
        "sqc2 $vf1, %0\n\t"
        "vaddx.z $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, %0"
        : "=m"(position)
        : "m"(object->position), "r"(0x3E4CCCCD)
        : "vf1", "vf2");
    func_L41_003DF440(object, *(s32 *)(player + 0x2F10), &position, entry != NULL,
                      result, *(f32 *)(*(u8 **)(player + 0x2EF0) + 0xF8));
    *(u32 *)(state + 0x48) &= ~(1u << index);
}
