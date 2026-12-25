#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
} Type3096A8Entry;

typedef struct {
    s32 unk0;
    u8 pad4[0x2C];
    Type3096A8Entry unk30[3];
    u8 pad78[0x4];
    s32 unk7C;
    s32 unk80;
    u8 pad84[0xDC];
    u8 unk160;
    u8 pad161[3];
    s32 unk164;
    u8 pad168[0xC];
    s32 unk174;
} Type3096A8;

extern s32 text_get(s32);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 arg0);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 gui_element_set_text(u32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 func_00506120(u32 id, u32 value);
extern s32 D_00221748;
extern u8 D_001CE0D8[];
extern Type3096A8 results_screen_state;

u8 D_0021F7B0 = 1;
u8 D_0021F7B1 = 0;

/* Shows each unlocked item in turn: sets its name and picture, slides the two halves in, holds,
   slides them out, and advances after the last one. */
void func_004B26F0(void) {
    f32 sp0;
    f32 sp4;
    f32 target_x;
    Type3096A8Entry *unlock;
    s32 handle;

    if (results_screen_state.unk164 == 0) {
        results_screen_state.unk160 = 0;
        results_screen_state.unk0++;
        return;
    }
    if (D_0021F7B1 == 0) {
        D_0021F7B1 = 1;
        unlock = &results_screen_state.unk30[results_screen_state.unk80];
        handle = ui_id_offset(&D_00221748, 0x3A);
        gui_element_set_text(handle, text_get(unlock->unk14));
        if (results_screen_state.unk174 != 0) {
            func_00499CE0(results_screen_state.unk174);
        }
        results_screen_state.unk174 = func_00499CA0(D_001CE0D8 + unlock->unk10 * 8, -1);
        gui_element_set_image_index(ui_id_offset(&D_00221748, 0x34), 1);
        func_00506120(ui_id_offset(&D_00221748, 0x34), results_screen_state.unk174);
    }
    if (results_screen_state.unk160 == 0) {
        results_screen_state.unk160 = 1;
        if (D_0021F7B0 != 0) {
            func_00497980(0x2B);
        } else {
            func_00497980(0x2D);
        }
    }
    gui_element_get_position(ui_id_offset(&D_00221748, 0x2E), &sp0, &sp4);
    sp0 -= 0.5f;
    target_x = 0.75f;
    if (D_0021F7B0 != 0) {
        target_x = 0.0f;
    }
    if (math_approach_fraction(&sp0, target_x, 0.0f, 0.05f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), sp0 + 0.5f, sp4);
        gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 0.5f - sp0, sp4);
        return;
    }
    if (D_0021F7B0 != 0) {
        results_screen_state.unk7C = 0x78;
        results_screen_state.unk160 = 0;
        D_0021F7B0 = 0;
        func_00497980(0x2C);
        return;
    }
    if (results_screen_state.unk80 < results_screen_state.unk164 - 1) {
        D_0021F7B0 = 1;
        D_0021F7B1 = 0;
        gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), -0.25f, sp4);
        gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 1.25f, sp4);
        results_screen_state.unk160 = 0;
        results_screen_state.unk80++;
        return;
    }
    D_0021F7B0 = 1;
    D_0021F7B1 = 0;
    results_screen_state.unk80 = 0;
    results_screen_state.unk160 = 0;
    results_screen_state.unk0++;
}
