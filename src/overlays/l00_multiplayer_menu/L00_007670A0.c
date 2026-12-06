#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_L00_0077D0F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0077D148(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
} Type1;

typedef struct {
    u8 pad0[0x3D0];
    u8 f3D0;
    u8 pad3D1[7];
    u8 f3D8;
    u8 pad3D9[0xB];
    s32 f3E4;
    Type1 f3E8;
    Type1 f3F4;
    s32 f400;
    u32 f404;
} Type2;

/* Initializes two work lists in a shared buffer on first use. */
void func_L00_007670A0(Type2 *arg0, u32 arg1, s32 arg2, s32 arg3)
{
    if (arg0->f3D0 == 0) {
        u32 buffer = arg1;
        s32 size;
        Type1 *first;
        Type1 *second;

        arg0->f3D8 = 0;
        arg0->f3E4 = arg3;
        arg0->f3D0 = 1;
        size = func_L00_0077D148(buffer, arg3 * 2, 0x1DC, 4);
        arg0->f400 = func_L00_0077D0F0(buffer, size, 0x1DC, 4);
        buffer += size;
        {
            u32 address = buffer;
            u32 alignment = 4;
            u32 remainder = address % alignment;

            if (remainder != 0) {
                address += alignment - remainder;
            }
            buffer = address;
        }
        arg0->f404 = buffer;
        func_0011A518((void *)buffer, 0, arg0->f3E4 * 8);
        first = &arg0->f3E8;
        second = &arg0->f3F4;
        first->f0 = 0;
        first->f8 = arg0->f404;
        first->f4 = 0;
        second->f0 = 0;
        second->f8 = arg0->f3E4 * 4 + arg0->f404;
        second->f4 = 0;
    }
}
