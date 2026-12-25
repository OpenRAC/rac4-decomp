#include "common.h"
#include "names/level_01.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x8];
    s32 linked_index;
    u8 pad1[0x40 - 0xC];
    s128 f40;
} Child;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x30 - 0x21];
    u8 f30;
    u8 pad2[0x74 - 0x31];
    u16 f74;
    u8 pad3[0xAC - 0x76];
    Child *fAC;
    u8 pad4[0xF0 - 0xB0];
    s128 fF0;
} Obj;

extern Obj *moby_array;

s32 D_00221F18 = 0;

void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

/* In state 0, copies the moby's rotation to pvar 0x40 and to the linked moby, sets state 1 and
   returns 1; otherwise returns 0. */
int func_L01_004BC7A0(Obj *moby) {
    Child *pvars;
    if (moby->f20 != 0) {
        return 0;
    }
    pvars = moby->fAC;
    *(s128 *)((u8 *)pvars + 0x40) = moby->fF0;
    moby_array[pvars->linked_index].fF0 = moby->fF0;
    D_00221F18 = 0;
    *(u8 *)((u8 *)moby + 0x30) = 0xFF;
    *(u16 *)((u8 *)moby + 0x74) |= 2;
    func_L01_00591BD8((u8 *)moby, 1, 0);
    return 1;
}
