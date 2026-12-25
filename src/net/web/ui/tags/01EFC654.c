/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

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

extern s32 libc_strlen(u8 *);
extern s32 func_01EFC000();
extern void func_01EFC994(Net *);
extern s32 func_01EFCFDC(s8 *, s32, s8 *, s32, s32);
extern s32 func_01EFD228(s8 *, s32);

/* Applies the on-screen keyboard's input to a text input: a control key is handled by
   func_01EFC000, otherwise the typed text is inserted at the cursor if the length limits allow. */
void func_01EFC654(Net *tag, Arg1 *keyboard) {
    u8 *value;
    Vtbl *vtbl;
    s8 *entered;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s3_2;
    s32 temp_v0_2;
    s32 temp_a0;
    u8 temp_a1;

    value = (u8 *)tag + 0xB8;
    vtbl = keyboard->vtbl;
    entered = vtbl->unk24(keyboard);
    temp_s3 = libc_strlen((u8 *)entered);
    temp_s4 = libc_strlen(value);
    temp_a1 = keyboard->unk0;
    if (temp_a1 != 0) {
        func_01EFC000(tag, temp_a1);
        return;
    }
    if ((temp_s3 > 0) && (*entered != 0) &&
        ((u32)(temp_s4 + libc_strlen((u8 *)entered)) < 0x201U) &&
        (func_01EFD228((s8 *)value, libc_strlen(value)) < tag->unk2D8)) {
        temp_s3_2 = tag->unk2C0;
        temp_v0_2 = func_01EFCFDC((s8 *)value, 0x200, entered,
                                  libc_strlen((u8 *)entered), tag->unk2C0);
        temp_a0 = tag->unk2E0;
        tag->unk2C0 = temp_v0_2;
        if (temp_a0 < temp_v0_2) {
            tag->unk2E0 = temp_v0_2;
        } else {
            tag->unk2E0 = temp_a0 + (temp_v0_2 - temp_s3_2);
        }
        func_01EFC994(tag);
    }
    vtbl = keyboard->vtbl;
    vtbl->unk40(keyboard);
}
