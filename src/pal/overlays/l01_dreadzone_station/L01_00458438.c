#include "common.h"
#include "names/pal/levels.h"

typedef union { u8 bytes[4]; s32 word; } PackedBytes;

typedef struct {
    char pad0[0x20];
    u8 f20;
    char pad21[0x8B];
    s32 *fAC;
} Type1;

extern u8 D_L01_003A6AE0[];
u8 *D_L01_00221818 = D_L01_003A6AE0;
u32 D_L01_0022181C = 0x7F804020;
PackedBytes D_L01_00221820 = { { 0x20, 0x40, 0x80, 0x00 } };
f32 D_L01_00221828[2] = { 0.5f, 0.5f };
f32 D_L01_00221830[2] = { 3.0f, 3.0f };
f32 D_L01_00221838[2] = { 1.5f, 1.5f };

extern s32 moby_pool_release(Type1 *);
extern void func_L01_00516098(Type1 *);

/* First call: fills the nine words at fAC from small globals, then runs the common update. */
void func_L01_00458438(Type1 *a0) {
    s32 *p = a0->fAC;

    if (a0->f20 == 0) {
        a0->f20 = 1;
        p[5] = (s32)D_L01_00221828;
        p[4] = (s32)D_L01_00221830;
        p[3] = 2;
        p[1] = (s32)D_L01_00221818;
        p[6] = D_L01_0022181C;
        p[7] = D_L01_00221820.word;
        p[2] = (s32)D_L01_00221838;
        p[0] = 0;
        p[8] = D_L01_0022181C;
        moby_pool_release(a0);
    }
    func_L01_00516098(a0);
}
