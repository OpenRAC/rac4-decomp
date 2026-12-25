#include "common.h"

typedef struct Type1 {
    s32 f00[3];
    s32 f0C;
    s32 f10;
    u8 pad[0xB8 - 0x14];
} Type1;
extern Type1 D_00330148[];

/* Stores value in the word at +0xC of record index of D_00330148 (0xB8-byte records) and clears the
   word after it. */
void func_L01_005EB228(s32 index, s32 value) {
    D_00330148[index].f0C = value;
    D_00330148[index].f10 = 0;
}
