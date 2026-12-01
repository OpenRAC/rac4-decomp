#include "common.h"

/* Clears bit 0 of the flags halfword, copies a word from the source record, sets the state word to 1, then calls the helper and releases the object when its code is in range. */
extern void func_L00_005DD4A0(void *);
extern s32 func_L01_00588B08(void *object);

void func_L01_00400FE8(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    u8 *src = *(u8 **)(object + 0x24);
    u16 t;

    *(u16 *)(object + 0x34) &= 0xFFFE;
    *(s32 *)(object + 0x98) = *(s32 *)(src + 0x10);
    *(s32 *)(state + 0x224) = 1;
    object[0x20] = 7;
    func_L01_00588B08(object);
    t = *(u16 *)(object + 0xBC);
    if ((u32)(t - 0x1F7) < 2 || (s16)t == 0x1FA) {
        func_L00_005DD4A0(object);
    }
}
