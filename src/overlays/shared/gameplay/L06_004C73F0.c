#include "common.h"

extern s32 func_L06_004C7518(void *a, s32 b);
extern void func_L06_004C7F78(void *a);
extern void func_L06_004C8068(int a1);

/* Creates the ring mobys (classes 0x2149 to 0x214D, chosen by mode and count), lists them in the
   vars, then spins and scales them. */
void func_L06_004C73F0(void *moby, s32 mode, s32 count) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 *rings;
    s32 ring;

    *(s16 *)(vars + 0xF8) = -1;
    if (mode == 1) {
        ring = func_L06_004C7518(moby, 0x2149);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)(vars + (*(s16 *)(vars + 0xF8) << 2) + 0xE0) = ring;
    } else if (mode == 2) {
        ring = func_L06_004C7518(moby, 0x214A);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)(vars + (*(s16 *)(vars + 0xF8) << 2) + 0xE0) = ring;
    } else {
        ring = func_L06_004C7518(moby, 0x214D);
        rings = (s32 *)(vars + 0xE0);
        *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
        *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        if (count > 0) {
            ring = func_L06_004C7518(moby, 0x214C);
            *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
            *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        }
        if (count >= 2) {
            ring = func_L06_004C7518(moby, 0x214B);
            *(s16 *)(vars + 0xF8) = *(s16 *)(vars + 0xF8) + 1;
            *(s32 *)((u8 *)rings + (*(s16 *)(vars + 0xF8) << 2)) = ring;
        }
    }
    func_L06_004C7F78(moby);
    func_L06_004C8068(moby);
}
