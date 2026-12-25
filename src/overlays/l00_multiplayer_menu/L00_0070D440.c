#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

extern u8 D_L00_003F40B8[];
extern s32 D_L00_003F41B8[5];
u8 D_L00_00220B0A = 0;
s32 D_L00_00220B0C = 0xffffffff;
s32 D_L00_00220B1C = 0xffffffff;
s32 D_L00_00220B20 = 0xffffffff;
s32 D_L00_00220B24 = 0xffffffff;
u8 D_L00_00220B14 = 0;
u8 D_L00_00220B15 = 0;
s32 D_L00_00220B18 = 0;
u8 D_L00_00220B28 = 0;
extern u8 D_L00_002233B8;
s32 D_L00_00220B04 = 4;
extern Slot D_L00_003B1738[5];
extern void func_L00_00710110(void);

/* Frees one entry of the window. */
static __inline__ void clear_slot(Slot *slot) {
    slot->f0 = -1;
    slot->f4 = 0;
    slot->f8 = 0;
    slot->fC = -1;
    slot->f10 = 0;
    slot->f20 = 0;
    slot->f24 = -1;
    slot->f28 = D_L00_00220B04;
}

/* Clears the state of the chat window: no text, no line chosen and all five entries free. */
void func_L00_0070D440(void) {
    Slot *slots;
    s32 i;

    D_L00_003F40B8[0] = 0;
    D_L00_00220B0A = 0;
    for (i = 0; i < 5; i++) {
        D_L00_003F41B8[i] = -1;
    }
    D_L00_00220B1C = -1;
    D_L00_00220B20 = -1;
    D_L00_00220B24 = -1;
    D_L00_00220B0C = -1;
    D_L00_00220B14 = 0;
    D_L00_00220B15 = 0;
    D_L00_00220B18 = 0;
    D_L00_00220B28 = 0;
    D_L00_002233B8 = 0;
    slots = D_L00_003B1738;
    for (i = 0; i < 5; i++) {
        clear_slot(&slots[i]);
    }
    func_L00_00710110();
}
