#include "common.h"

typedef struct {
    s32 f0;
    s8 f4[2];
    u8 pad[2];
    s32 f8;
    s32 fC;
} Type1;

typedef struct {
    u8 pad[0x19C];
    void *next;
} Type2;

extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_007093B8(void *);
extern void func_L00_007094D8(void *);
extern s32 func_L00_007095C8(s32, void *, s32);

extern s32 D_002233A4;
extern Type1 D_003E4F00[];
extern Type2 D_003E5290[];
extern char D_003F2290[];

u8 D_00220A02 = 0;
u8 D_00220A03 = 0;
s32 D_00220A04 = 0;
s32 D_00220A08 = 0;
void *D_00220A0C = 0;
s32 D_00220A10 = 0;
s32 D_00220A14 = 0;
s32 D_00220A18 = 0;
s32 D_00220A1C = 0;
s32 D_00220A24 = 0;
void *D_00220A28 = 0;
void *D_00220A2C = 0;
u8 D_00220A30 = 0;
s32 D_00220A34 = 0;

/* Initialize the handler table and record free list, then install the message callbacks. */
void func_L00_00709158(void)
{
    s32 i;
    s32 j;
    s32 slot;

    D_00220A02 = 1;
    for (i = 0; i < 57; i++) {
        D_003E4F00[i].f0 = i;
        for (j = 1; j >= 0; j--) {
            D_003E4F00[i].f4[j] = 0;
        }
    }

    D_00220A04 = 0;
    D_00220A08 = func_L00_00709318((s32)func_L00_007095C8, 0, 1);

    for (slot = 127; slot >= 0; slot--) {
        D_003E5290[slot].next = &D_003E5290[slot + 1];
    }
    D_003E5290[127].next = 0;
    D_00220A0C = D_003E5290;
    D_003F2290[0] = 0;
    D_00220A10 = 0;
    D_00220A14 = 0;
    D_00220A18 = 0;
    D_00220A1C = 0;
    D_00220A24 = 0;
    D_00220A28 = 0;
    D_00220A2C = 0;
    D_00220A30 = 0;
    D_00220A34 = 0;
    D_00220A03 = 0;
    *(s32 *)((u8 *)D_002233A4 + 0x24) = (s32)((u8 *)func_L00_007093B8 + 8);
    *(s32 *)((u8 *)D_002233A4 + 0x20) = (s32)func_L00_007094D8;
}
