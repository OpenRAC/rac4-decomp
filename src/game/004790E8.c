#include "common.h"

typedef struct {
    u8 pad0[0x100];
    s32 f100[4];
    s32 f110[4];
    u8 *f120[4];
    f32 f130[4];
    u8 pad140[4];
    u8 *f144;
    s32 f148;
} Type1;

extern void func_00461E90(void *arg0);
extern u8 *func_0046B930(s32 classId, s32 flags);

extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern u8 *D_3367BC[];

// Spawns and initializes a child object in the next slot of arg0 if under capacity.
void func_004790E8(Type1 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u8 *moby;
    s32 flag;

    if (arg0->f148 == 4 || arg2 >= 9) {
        return;
    }
    flag = 0;
    if (D_0021EDD4 == 0 && D_0021EDD8 == 1 && *(s16 *)(arg0->f144 + 0xBC) == 0x23F7 && *(u8 **)(D_3367BC[0] + 0x2EF0) == arg0->f144) {
        flag = 1;
    }
    moby = func_0046B930(*(s16 *)(arg0->f144 + 0xBC), 0x80);
    if (moby == 0) {
        return;
    }
    *(u16 *)(moby + 0x74) = *(u16 *)(arg0->f144 + 0x74);
    *(u16 *)(moby + 0x32) = *(u16 *)(arg0->f144 + 0x32);
    *(u64 *)(moby + 0x38) = *(u64 *)(arg0->f144 + 0x38);
    *(f32 *)(moby + 0x70) = *(f32 *)(arg0->f144 + 0x70);
    *(u32 *)(moby + 0x60) = *(u32 *)(arg0->f144 + 0x60);
    *(u8 *)(moby + 0x31) = 1;
    *(s16 *)(moby + 0xBC) = 3;
    *(u8 *)(moby + 0x30) = 0;
    *(u16 *)(moby + 0x34) = 0x80A;
    *(u16 *)(moby + 0x34) |= *(u16 *)(arg0->f144 + 0x34) & 0x8000;
    *(s32 *)(moby + 0x98) = 0;
    if (flag != 0) {
        func_00461E90(moby);
    }
    *(s8 *)(moby + 0x23) = arg1;
    arg0->f110[arg0->f148] = arg2;
    arg0->f100[arg0->f148] = arg1;
    arg0->f130[arg0->f148] = arg3;
    arg0->f120[arg0->f148] = moby;
    arg0->f148++;
}
