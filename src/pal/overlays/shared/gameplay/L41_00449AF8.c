#include "common.h"

extern void func_0046C6B0(void *);

/* Deletes the two display mobys held in the pad's pvars and clears the pointers and the word at
   +0x84. */
void func_L41_00449AF8(void *pad) {
    void *object = *(void **)((u8 *)pad + 0xAC);
    void *first = *(void **)((u8 *)object + 0x18);
    void *second;
    if (first != 0) {
        func_0046C6B0(first);
    }
    second = *(void **)((u8 *)object + 0x1C);
    *(void **)((u8 *)object + 0x18) = 0;
    if (second != 0) {
        func_0046C6B0(second);
    }
    *(void **)((u8 *)object + 0x1C) = 0;
    *(s32 *)((u8 *)object + 0x84) = 0;
}
