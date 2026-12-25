#include "common.h"
extern u8 D_001DFC60[];
extern s32 D_001DFCF0[];
extern u8 D_001C2040[];
extern s32 D_00221E2C;
extern s32 D_00221E18[];
extern void func_004E7830(s32);
extern void func_00489C28(s32);
extern void func_001634A8(s32);
extern s32 func_00163808(s32, s32, s32, s32, s32, s32, s32);
extern void func_00461EA0(s32, s32, s32, void *, void *);
/* Loads texture set `set_id` of the second streamed group from disc and uploads it to GS memory,
   unless it is already the one loaded. */
void func_00462160(s32 set_id)
{
    u8 *state = D_001DFC60;
    if (*(s32 *)(state + 0x58) != set_id) {
        s32 buffer;
        u8 *e;
        s32 g;
        *(s32 *)(state + 0x58) = set_id;
        func_004E7830(1);
        buffer = D_00221E18[1 - D_00221E2C];
        func_00489C28(1);
        func_001634A8(1);
        e = D_001C2040 + set_id * 8;
        func_00163808(0, buffer, *(s32 *)(D_001C2040 + set_id * 8 + 0xB50) + *(s32 *)(D_001C2040 + 0x9AC), *(s32 *)(D_001C2040 + set_id * 8 + 0xB54), 0, 0, 0);
        g = D_001DFCF0[9];
        func_00461EA0(D_001DFCF0[15], g, buffer, state + 0x5C, state + 0x60);
    }
}
