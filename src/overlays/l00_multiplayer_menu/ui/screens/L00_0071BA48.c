#include "common.h"

typedef struct {
    u8 pad0[0xA9];
    u8 unkA9;
    u8 padAA[0x238 - 0xAA];
    s32 unk238;
    s32 unk23C;
    u32 unk240;
    u8 pad244[0x250 - 0x244];
    u32 unk250;
} Type0;

extern s32 func_L00_00623A60(s32, s32, s32, s32);
extern s32 func_L00_00623B08(s32, s32);
extern s32 func_L00_00623B50(s32);
extern s32 func_L00_00623C30(s32, s32, s32);

/* Shows help text `hint` in the screen's frame slot, or clears it for -1; unchanged text is not
   set again. */
void func_L00_0071BA48(Type0 *screen, u32 hint) {
    s32 layer;
    u32 frame;
    frame = screen->unk250;
    if (frame < 4) {
        layer = (screen->unkA9 ^ 1) ? 0 : 4;
        if (screen->unk238 == hint) {
            if (hint != 0xFFFFFFFFU) return;
        }
        screen->unk238 = hint;
        if (hint == 0xFFFFFFFFU) {
            func_L00_00623B50(layer);
            return;
        }
        func_L00_00623A60(layer, frame, screen->unk240 | hint, 0);
        func_L00_00623C30(layer, screen->unk250, 1);
        func_L00_00623B08(layer, screen->unk250);
    }
}
