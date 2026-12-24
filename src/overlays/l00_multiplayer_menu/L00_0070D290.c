#include "common.h"

typedef struct {
    s32 id;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

u8 D_00220B08 __attribute__((weak)) = 0;
u8 D_00220B09 __attribute__((weak)) = 0;
u8 D_00220B0A __attribute__((weak)) = 0;
s32 D_00220B0C __attribute__((weak)) = 0;
u8 D_00220B14 __attribute__((weak)) = 0;
u8 D_00220B15 __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;
s32 D_00220B1C __attribute__((weak)) = -1;
s32 D_00220B20 __attribute__((weak)) = -1;
s32 D_00220B24 __attribute__((weak)) = -1;
u8 D_00220B28 __attribute__((weak)) = 0;
s32 D_00220B04 __attribute__((weak)) = 0;
extern u8 D_L00_003F40B8[];
extern s32 D_L00_003F41B8[5];
extern s32 D_L00_003F41D0[15];
extern s32 D_004D75A8[15];
extern char D_002233B8[8];
extern Slot D_003B1738[5];
extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_00709378(s32, s32);
extern void func_00162968(s32, s32 *);

static __inline__ void clearSlot(Slot *p) {
        p->id = -1;
        p->f4 = 0;
        p->f8 = 0;
        p->fC = -1;
        p->f10 = 0;
        p->f20 = 0;
        p->f24 = -1;
        p->f28 = D_00220B04;
}

/* Resets the lobby menu state, registers its entries and clears the player slots. */
void func_L00_0070D290(void)
{
    s32 i;
    s32 j;
    s32 slot;

    D_00220B08 = 1;
    D_L00_003F40B8[0] = 0;
    D_00220B09 = 0;
    D_00220B0A = 0;
    {
        s32 v = -1;
        for (j = 4; j >= 0; j--)
            D_L00_003F41B8[j] = v;
    }
    D_00220B14 = 0;
    D_00220B15 = 0;
    D_00220B18 = 0;
    D_00220B1C = -1;
    D_00220B20 = -1;
    D_00220B24 = -1;
    D_00220B28 = 0;
    D_00220B0C = -1;
    D_002233B8[0] = 0;
    for (i = 0; i < 15; i++) {
        s32 value = func_L00_00709318(D_004D75A8[i], 0, 0);
        s32 *row = &D_L00_003F41D0[i];

        *row = value;
        for (slot = 0; slot < 2; slot++) {
            func_L00_00709378(D_L00_003F41D0[i], slot);
        }
    }
    for (j = 0; j < 5; j++) {
        clearSlot(&D_003B1738[j]);
    }
    func_00162968(5, D_L00_003F41B8);
}
