/* Not matching yet: SIZE ours 212 / retail 204 (tools/try_func.py func_00161BA0 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    int f0;
    void *f4;
    void *f8;
    int fC;
    void *f10;
    int f14;
    int f18;
    u32 f1C;
    u32 f20;
    u8 pad24[0x30 - 0x24];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
} Unk_002173B8;

extern void func_0011A518(void *, s32, s32);
extern int func_001269A0(void *, void *, s32);
extern int func_00127AD0();
extern void func_00161890(void);

extern Unk_002173B8 D_00173BB8;
extern s32 D_00212738[];
extern u8 D_002128B0[];
extern u8 D_0022597F[];
s32 D_0021E074 = 0;

/* One-time init: set up the shared 0x800-byte buffer, register the handler and
   clear the ten-entry state table; returns 1 once initialized, 0 on failure. */
s32 func_00161BA0(void) {
    Type1 tp;
    s32 r;
    s32 i;

    if (D_0021E074 == 0) {
        func_0011A518(D_002128B0, 0, 0x800);

        tp.f4 = func_00161890;
        tp.fC = 0x800;
        tp.f8 = D_002128B0;
        tp.f20 = 0;

        r = func_001269A0(&tp, tp.f10 = D_0022597F, tp.f14 = 1);
        D_00173BB8.f0 = r;
        if (r == -1) {
            return 0;
        }

        func_00127AD0(r, 0);

        for (i = 9; i >= 0; i--) {
            D_00212738[i] = 0;
        }

        D_0021E074 = 1;
    }
    return 1;
}
