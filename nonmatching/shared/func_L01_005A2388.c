/*
 * BYTES 88/328 (29 words differ). Prologue scheduling, field store order and the final VU delay-slot store differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_005A2388 nonmatching/shared/func_L01_005A2388.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q position;
    u8 *object;
    u16 f14;
    u16 active;
    u16 f18;
    u16 pad1A;
    u16 flags;
    u16 f1E;
    u8 pad20[0x1D];
    u8 slot;
    u8 pad3E[0x12];
    u8 *objects[8];
    s32 values[8];
} Target;

extern Target *func_0047BBD8(void *);
extern void func_L00_005F1430(void *);
extern s32 func_0047BC10(void *);
extern void func_L01_005A2D10(void *);
extern u8 *func_00476690(void *);
extern vu0_q func_L01_005A6D08(void *, s32);

/* Set an object's target slot and refresh the stored target position. */
void func_L01_005A2388(u8 *object, u8 *target, s32 value)
{
    Target *state;
    s32 i;
    s32 slot = 0;
    u8 *data;

    if (target == NULL)
        return;
    state = func_0047BBD8(object);
    if (state == NULL)
        return;
    func_L00_005F1430(object);
    for (i = 0; i < 8; i++) {
        if (state->objects[i] == target) {
            slot = i;
            break;
        }
        if (state->objects[i] == NULL)
            slot = i;
    }
    if (state->objects[slot] != target) {
        state->objects[slot] = target;
        state->values[slot] = 0;
    }
    state->f18 = 0;
    state->object = state->objects[slot];
    state->active = 1;
    state->f14 = func_0047BC10(state->object);
    state->f1E = value;
    state->slot = slot;
    func_L01_005A2D10(object);
    if (state->flags & 0x80) {
        __asm__(
            "qmtc2 %2, $vf2\n\t"
            "lqc2 $vf1, %1\n\t"
            "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
            "sqc2 $vf1, %0\n\t"
            "vmove.w $vf1, $vf0\n\t"
            "sqc2 $vf1, %0"
            : "=m"(state->position)
            : "m"(*(vu0_q *)state->object), "r"(0x3A800000)
            : "vf1", "vf2");
    } else {
        data = func_00476690(state->object);
        state->position = func_L01_005A6D08(state->object, *(s32 *)(data + 0x74));
    }
}
