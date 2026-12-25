#include "common.h"
#include "names/level_01.h"

extern void func_L00_00596A28(s32, s32, s32, s32);
extern void func_L00_005B0038(void *, void (*)(void), void *);
extern void func_L01_0052CB48(s32, s32);
extern void func_L01_0052EBD0(void);
extern s32 draw_callbacks;
extern u8 scripted_scene[];

/* Per-frame effects of a scripted scene: colors two of its mobys and, inside six frame ranges,
   registers a draw callback and switches the state of one of them (func_L01_0052CB48 with 0 to
   6). */
void func_L01_0052EF80(void) {
    u8 *scene;
    s32 moby_a;
    s32 moby_b;

    func_L00_00596A28(3, 0x96, 0, 0);
    func_L00_00596A28(4, 0x96, 0, 0);
    scene = scripted_scene;
    moby_a = *(s32 *)(scene + 0x218);
    moby_b = *(s32 *)(scene + 0x20C);
    if ((u32)(*(s32 *)(scene + 0x74) - 0xCF4) < 0x58U) {
        func_L01_0052CB48(moby_a, 0);
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xD49) < 0x5FU) {
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
        func_L01_0052CB48(moby_a, 1);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xDA8) < 0x4BU) {
        func_L01_0052CB48(moby_a, 2);
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xDF3) < 0x44U) {
        func_L01_0052CB48(moby_a, 3);
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xE62) < 0x1FU) {
        func_L01_0052CB48(moby_a, 5);
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xE81) < 0x1AU) {
        func_L01_0052CB48(moby_a, 6);
        func_L00_005B0038(&draw_callbacks, func_L01_0052EBD0, moby_b);
    }
}
