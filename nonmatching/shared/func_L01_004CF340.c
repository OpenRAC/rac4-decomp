/*
 * SIZE ours 620 / disc 640. Flag restoration uses a common inline helper; the pointer reloads and the VU height adjustment schedule differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004CF340 nonmatching/shared/func_L01_004CF340.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    s32 enabled;
    void (*notify)(void *, s32);
} Callbacks;

extern u8 *D_00222D14;
extern Callbacks *D_0022201C;
extern u8 *D_0021DFF0;
extern vu0_q D_00242360[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ void restore_object(u8 *object)
{
    u8 *class_data = *(u8 **)(object + 0x24);
    *(u16 *)(object + 0x34) &= 0xFFBE;
    *(u16 *)(object + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
    *(s32 *)(object + 0x98) = *(s32 *)(class_data + 0x10);
}

static __inline__ void lower_height(vu0_q *out, const vu0_q *position, u32 bits)
{
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "qmtc2 %2, $vf2\n\t"
        "vsubx.z $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, %0"
        : "=m"(*out) : "m"(*position), "r"(bits) : "vf1", "vf2");
}

/* Restore the object and its linked parts, then refresh the linked height. */
void func_L01_004CF340(u8 *object, s32 include_extra)
{
    u8 *state = *(u8 **)(object + 0xAC);
    u8 *linked = *(u8 **)(state + 0xC);
    u8 *part;
    u8 *part_state;
    s32 index;
    s32 i;
    vu0_q start;
    vu0_q end;

    if (linked != NULL)
        restore_object(linked);

    part = *(u8 **)(state + 0x20);
    if (part != NULL) {
        part_state = *(u8 **)(part + 0xAC);
        if (part_state != NULL)
            *(u16 *)(part_state + 0x16) = 0;
        part = *(u8 **)(state + 0x20);
        *(u16 *)(part + 0x34) &= 0xFFBE;
    }
    part = *(u8 **)(state + 0x24);
    if (part != NULL)
        *(u16 *)(part + 0x34) &= 0xFFBE;

    index = *(s32 *)(state + 0x2F4);
    if (index != -1) {
        part = D_00222D14 + (index << 8);
        if (part != NULL && *(s16 *)(part + 0xBC) == 0x261E &&
            D_0022201C != NULL && D_0022201C->enabled) {
            D_0022201C->notify(part, 0x2554);
            if (D_0021DFF0[0x2F] != 0)
                D_0022201C->notify(part, 0x261F);
        }
    }
    if (include_extra) {
        for (i = 0; i < 2; i++) {
            index = *(s32 *)(state + (i == 0 ? 0x2B8 : 0x2F8));
            if (index != -1) {
                part = D_00222D14 + (index << 8);
                if (part != NULL)
                    restore_object(part);
            }
        }
    }

    restore_object(object);
    linked = *(u8 **)(state + 0xC);
    if (linked != NULL && D_0021DFF0[0x2A] == 0 && *(s16 *)(linked + 0xBC) == 0x1A27) {
        __asm__(
            "lqc2 $vf1, %1\n\t"
            "qmtc2 %2, $vf2\n\t"
            "vaddx.z $vf1, $vf1, $vf2x\n\t"
            "sqc2 $vf1, %0"
            : "=m"(start) : "m"(*(vu0_q *)(linked + 0x10)), "r"(0x3F800000)
            : "vf1", "vf2");
        linked = *(u8 **)(state + 0xC);
        lower_height(&end, (vu0_q *)(linked + 0x10), 0x3F000000); /* 0.5f */
        if (func_00441088(&start, &end, 0x1002, *(u8 **)(state + 0xC), 0)) {
            linked = *(u8 **)(state + 0xC);
            *(vu0_q *)(linked + 0x10) = D_00242360[0];
            linked = *(u8 **)(state + 0xC);
            lower_height((vu0_q *)(linked + 0x10), (vu0_q *)(linked + 0x10), 0x3E99999A); /* 0.3f */
        }
        linked = *(u8 **)(state + 0xC);
        *(f32 *)(*(u8 **)(linked + 0xAC) + 0x54) = *(f32 *)(linked + 0x18);
    }
}
