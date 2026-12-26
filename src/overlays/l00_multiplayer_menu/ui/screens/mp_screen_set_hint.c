#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA9];
    u8 unkA9;
    u8 padAA[0x238 - 0xAA];
    s32 hint;
    s32 unk23C;
    u32 widget_id_base;
    u8 pad244[0x250 - 0x244];
    u32 hint_element;
} MpScreen;

extern s32 func_L00_00623A60(s32, s32, s32, s32);
extern s32 func_L00_00623B08(s32, s32);
extern s32 func_L00_00623B50(s32, u32);
extern s32 func_L00_00623C30(s32, s32, s32);

/* Shows help text `hint` in the screen's frame slot, or clears it for -1; unchanged text is not
   set again. */
void mp_screen_set_hint(MpScreen *screen, u32 hint) {
    s32 layer;
    u32 frame;
    frame = screen->hint_element;
    if (frame < 4) {
        layer = (screen->unkA9 ^ 1) ? 0 : 4;
        if (screen->hint == hint) {
            if (hint != 0xFFFFFFFFU) return;
        }
        screen->hint = hint;
        if (hint == 0xFFFFFFFFU) {
            func_L00_00623B50(layer, frame);
            return;
        }
        func_L00_00623A60(layer, frame, screen->widget_id_base | hint, 0);
        func_L00_00623C30(layer, screen->hint_element, 1);
        func_L00_00623B08(layer, screen->hint_element);
    }
}
