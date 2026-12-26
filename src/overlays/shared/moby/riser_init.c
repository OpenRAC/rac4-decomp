#include "common.h"
#include "names/levels.h"

typedef int q128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005DD8A8(void *, void *, void *);
extern void func_L00_005E4118(void *);
extern void func_L00_005E7B60(void *, s32);
extern void riser_set_action(void *object, s32 action);

// Set up the object at +0xAC: give it a 0x80-byte block and copy its state from the parent.
void riser_init(void *moby) {
    u8 *pvars;
    u8 *child;
    u16 sp0;
    s32 sp4;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    child = func_L00_005DD000(0x24AE, 0x80);
    *(u8 **)(pvars + 0x60) = child;
    if (child == 0) {
        func_L00_005DD4A0(moby);
        return;
    }
    *(s32 *)(pvars + 0x64) = 0;
    riser_set_action(moby, 1);
    *(s32 *)((u8 *)moby + 0x98) = 0;
    *((u8 *)moby + 0x31) = 1;
    *(u16 *)((u8 *)moby + 0x34) = (u16)(*(u16 *)((u8 *)moby + 0x34) & 0xFFFE);
    func_L00_005DD8A8(moby, &sp0, &sp4);
    *(u16 *)((u8 *)moby + 0x74) = sp0;
    *(u16 *)(*(u8 **)(pvars + 0x60) + 0x74) = sp0;
    func_L00_005E7B60(*(u8 **)(pvars + 0x60), 0x24AE);
    func_L00_005E4118(*(u8 **)(pvars + 0x60));
    *(u16 *)(*(u8 **)(pvars + 0x60) + 0x34) = (u16)(*(u16 *)(*(u8 **)(pvars + 0x60) + 0x34) | 1);
    (*(u8 **)(pvars + 0x60))[0x31] = 0;
    *(s32 *)(*(u8 **)(pvars + 0x60) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x60) + 0x24) + 0x10);
    (*(u8 **)(pvars + 0x60))[0x20] = 5;
    (*(u8 **)(pvars + 0x60))[0x30] = 0x40;
    *(u16 *)(*(u8 **)(pvars + 0x60) + 0x32) = 0x40;
    *(q128 *)(*(u8 **)(pvars + 0x60) + 0xF0) = *(q128 *)((u8 *)moby + 0xF0);
    *(f32 *)(pvars + 0x54) = 4.0f;
    *(s32 *)(pvars + 0x58) = 1;
    *(u16 *)((u8 *)moby + 0x36) = (u16)(*(u16 *)((u8 *)moby + 0x36) | 0x10);
}
