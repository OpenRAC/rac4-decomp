#include "common.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *func_L01_006B4FC0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    u8 f0[0x594];
    u8 f594[0xA];
    u8 f59E[0xA];
    u8 f5A8[0xC];
    s32 f5B4[0xA];
} Type1;

extern Type1 D_36D600[];

// Opens a stream on target (kind 3) and writes a word and two bytes, then stores the third argument into D_36D600 by kind and clears the word for the index.
void func_L41_0040F5C0(void *target, s32 a1, s32 a2, s32 a3) {
    struct { char byte; char pad[15]; int value; } temp;
    void *stream = func_L01_006B4FC0(target, 3, 0, 0xFA);
    if (stream != 0) {
        temp.value = a1;
        func_L00_006EC318(stream, &temp.value, 4);
        temp.byte = a2;
        func_L00_006EC318(stream, (int *)&temp.byte, 1);
        temp.byte = a3;
        func_L00_006EC318(stream, (int *)&temp.byte, 1);
    }
    if (a2 == 1) {
        D_36D600[0].f594[a1] = a3;
    } else if (a2 == 2) {
        D_36D600[0].f59E[a1] = a3;
    } else if (a2 == 3) {
        D_36D600[0].f5A8[a1] = a3;
    }
    D_36D600[0].f5B4[a1] = 0;
}
