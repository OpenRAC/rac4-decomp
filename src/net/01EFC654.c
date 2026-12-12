/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Vtbl Vtbl;
typedef struct Net Net;
typedef struct Arg1 Arg1;

struct Vtbl {
    u8 pad0[0x24];
    s8 *(*unk24)(Arg1 *);
    u8 pad1[0x40 - 0x28];
    void (*unk40)(Arg1 *);
};

struct Net {
    u8 pad0[0xB8];
    u8 buf[0x208];
    s32 unk2C0;
    u8 pad1[0x14];
    s32 unk2D8;
    s32 unk2DC;
    s32 unk2E0;
};

struct Arg1 {
    u8 unk0;
    u8 pad0[0xD7];
    Vtbl *vtbl;
};

extern s32 func_0011AB04(u8 *);
extern s32 func_01EFC000();
extern void func_01EFC994(Net *);
extern s32 func_01EFCFDC(s8 *, s32, s8 *, s32, s32);
extern s32 func_01EFD228(s8 *, s32);

void func_01EFC654(Net *arg0, Arg1 *arg1) {
    u8 *temp_s2;
    Vtbl *vtbl;
    s8 *temp_v0;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s3_2;
    s32 temp_v0_2;
    s32 temp_a0;
    u8 temp_a1;

    temp_s2 = (u8 *)arg0 + 0xB8;
    vtbl = arg1->vtbl;
    temp_v0 = vtbl->unk24(arg1);
    temp_s3 = func_0011AB04((u8 *)temp_v0);
    temp_s4 = func_0011AB04(temp_s2);
    temp_a1 = arg1->unk0;
    if (temp_a1 != 0) {
        func_01EFC000(arg0, temp_a1);
        return;
    }
    if ((temp_s3 > 0) && (*temp_v0 != 0) &&
        ((u32)(temp_s4 + func_0011AB04((u8 *)temp_v0)) < 0x201U) &&
        (func_01EFD228((s8 *)temp_s2, func_0011AB04(temp_s2)) < arg0->unk2D8)) {
        temp_s3_2 = arg0->unk2C0;
        temp_v0_2 = func_01EFCFDC((s8 *)temp_s2, 0x200, temp_v0,
                                  func_0011AB04((u8 *)temp_v0), arg0->unk2C0);
        temp_a0 = arg0->unk2E0;
        arg0->unk2C0 = temp_v0_2;
        if (temp_a0 < temp_v0_2) {
            arg0->unk2E0 = temp_v0_2;
        } else {
            arg0->unk2E0 = temp_a0 + (temp_v0_2 - temp_s3_2);
        }
        func_01EFC994(arg0);
    }
    vtbl = arg1->vtbl;
    vtbl->unk40(arg1);
}
