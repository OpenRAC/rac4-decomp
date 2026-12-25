#include "common.h"
#include "names/levels.h"

extern s32 func_004DAC28(s32, s32, f32);
extern s32 func_00540020(s32);
extern void func_005C19A0(s32, s32);
extern void func_005C1A90(s32, u32);
extern void func_L00_0069BED8(s32, f32, f32);
extern s32 gui_element_set_color_by_id_level(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern f32 D_002203DC;
extern f32 D_002203FC;
extern f32 D_00381598[];
extern f32 D_003815B0[];
extern u8 D_375B50[];
f32 D_002212D8[2] = { 0.0f, 0.0f };

/* Presses a command menu button: starts the player's 4.0 timer, flags the slot and shows its
   label on element 0xA0001, sized to the text width. */
void func_L41_0040EF58(s32 player, s32 button) {
    f32 width;
    f32 f0;
    f32 f1;
    f32 text_width;
    s32 slot_offset;
    s32 screen_index;
    s32 previous_context;
    s32 label;
    u8 *slot;

    width = 0.15f;
    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    screen_index = func_00540020(player);
    slot_offset = button * 0x18 + player * 0x60;
    D_002212D8[player] = 4.0f;
    slot = (u8 *)D_375B50 + slot_offset;
    slot[0x14] = 1;
    func_L00_0069D028(0xA0001, 1);
    func_005C19A0(0xA0001, *(s32 *)(D_375B50 + 8 + slot_offset));
    label = *(s32 *)(D_375B50 + 8 + slot_offset);
    f1 = D_003815B0[screen_index];
    if (label != 0 && f1 != 0.0f) {
        text_width = (f32)func_004DAC28(label, -1, f1 * D_002203DC) / D_002203FC;
    } else {
        text_width = 0.0f;
    }
    f0 = text_width * 0.5f + 0.03f;
    if (width < f0) {
        width = f0;
    }
    func_L00_0069BED8(0xA0001, width, D_00381598[screen_index] + 0.055f);
    func_005C1A90(0xA0001, 0x80D0D0D0);
    gui_element_set_color_by_id_level(0xA0001, 0x40000000);
    func_L00_0069DC48(previous_context);
}
