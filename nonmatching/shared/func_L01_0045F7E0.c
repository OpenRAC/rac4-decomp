/*
 * SIZE ours 312 / disc 328. List iteration branches, register allocation, and scheduling around the two height updates differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0045F7E0 nonmatching/shared/func_L01_0045F7E0.c --diff
 */
#include "vu0.h"

extern u8 *D_00222D14;
extern s32 D_00222D60;
extern s16 *D_0028BFE0[];
extern u8 D_001F1400[];
extern void func_00473A88(void *, u8, s32);

static __inline__ void set_height(u8 *object, u32 height)
{
    __asm__(
        "lqc2 $vf1, %0\n\t"
        "qmtc2 %1, $vf2\n\t"
        "vaddx.z $vf1, $vf0, $vf2x\n\t"
        "sqc2 $vf1, %0"
        : "+m"(*(vu0_q *)(object + 0x10)) : "r"(height) : "vf1", "vf2");
}

/* Start the object and move the linked objects to their initial heights. */
s32 func_L01_0045F7E0(u8 *object)
{
    u8 *state;
    s32 list_index;
    s16 *entry;
    u8 *base;
    u8 *linked;

    if (object[0x20] != 0)
        return 0;
    state = *(u8 **)(object + 0xAC);
    object[0x30] = 0xFF;
    *(s32 *)(state + 0x24) = 0;
    list_index = *(s32 *)(state + 0x1C);
    entry = D_0028BFE0[list_index];
    for (;;) {
        list_index = *(s32 *)(state + 0x1C);
        base = D_00222D14;
        if ((list_index & 0xFF) == 0xFF || D_00222D60 < list_index || entry == NULL)
            break;
        if (entry[-1] < 0 && entry != D_0028BFE0[list_index])
            break;
        linked = base + ((*entry & 0x7FFF) << 8);
        if (linked == NULL)
            break;
        entry++;
        set_height(linked, 0x43488000); /* 200.5f */
    }

    linked = base + (*(s32 *)(state + 0x20) << 8);
    *(u16 *)(linked + 0x34) |= 3;
    set_height(linked, 0x4346B9DB);
    *(s32 *)(linked + 0x98) = 0;
    linked[0x31] = 0;
    *(u16 *)(D_001F1400 + 0x4D64) = 0;
    *(u16 *)(D_001F1400 + 0x48D8) = 0;
    *(u16 *)(D_001F1400 + 0x59C4) = 0;
    func_00473A88(object, 1, 0);
    return 1;
}
