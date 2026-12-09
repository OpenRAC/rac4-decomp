#include "common.h"

typedef struct {
    u8 pad0[0xE0];
    u32 flags[0x40];
} FlagRecord;

extern FlagRecord D_1DFD70[];
extern s32 D_21DA48;

/* Sets a flag for the given bit index in the object's selected record. */
void func_00526E80(u8 *object, s32 bit)
{
    s32 word;
    s32 shift;
    s32 index;

    if (object[0x266D] != 0) {
        word = bit / 32;
        shift = bit - word * 32;
        index = (*(s32 (**)(u8 *))(*(u8 **)(object + 0x14) + 0x4C))(object);
        D_1DFD70[(&D_21DA48)[index]].flags[word] |= 1u << shift;
    }
}
