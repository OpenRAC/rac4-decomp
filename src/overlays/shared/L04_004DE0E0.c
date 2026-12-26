#include "common.h"
#include "names/level_04.h"

extern void *func_00615740(s32 id);
extern void func_L00_0059B0F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 D_222390;
extern u8 view_cameras_short[];

// Per-object setup: unless the record is busy in mode 5, clear this index's entries, set the +0x7E short and call func_L00_0059B0F0.
void func_L04_004DE0E0(u8 *obj) {
    s32 id = *(s32 *)(obj + 0x94);
    u8 *rec = func_00615740(id);
    u8 *cell = (u8 *)((*(s16 *)(obj + 0x84) << 5) + D_222390);
    u8 *tab = *(u8 **)(cell + 0x1C);

    if (*(s32 *)(rec + 0x2EF4) == 0 || *(s32 *)(rec + 0x2F18) != 5) {
        u8 *slot = tab + id * 4;
        u8 *ent = view_cameras_short + id * 0x470;

        ent[0x2B3] = 0;
        *(s16 *)(obj + 0x7E) = 2;
        *(s32 *)(ent + 0x24C) = 0;
        *(f32 *)(ent + 0x2D8) = 0.018f;
        *(f32 *)(ent + 0x2C8) = 0.018f;
        *(s32 *)(rec + 0x2DDC) = 0;
        *(s32 *)(slot + 0x20) = 0;
        func_L00_0059B0F0(id, 0x1E, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
    }
}
