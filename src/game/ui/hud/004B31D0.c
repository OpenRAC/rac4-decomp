#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x78];
    s32 f7C;
    s32 f80;
    u8 pad84[0xDC];
    u8 f160;
    u8 pad161[0x13];
    s32 f174;
} Unk3096A8;

extern Unk3096A8 results_screen_state;
extern s32 D_00221748;
extern u8 D_001CE0D8[][8];

u8 D_0021F7C8 = 0;
s32 D_00221738 = 0;
union FloatBits {f32 value; u32 bits;}; union FloatBits D_0022173C = {0.0f};

extern s32 func_0046A350(void);
extern void *ui_id_offset(void *, s32);
extern void gui_element_get_position(void *, f32 *, f32 *);
extern u8 *func_004FBF90(s32, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(void *, s32);
extern void gui_element_set_size(void *, f32, f32);
extern void gui_element_set_image_index(void *, s32);
extern s32 gui_element_set_color(void *, u32);
extern void gui_element_set_alpha(void *, f32);
extern void gui_element_set_position(void *, f32, f32);
extern void func_00499CE0(s32);
extern s32 func_00499CA0(void *, s32);
extern void func_00506120(void *, s32);
extern void func_00497980(s32);
extern f32 math_approach_fraction(f32 *, f32, f32, f32);
extern f32 lerp_float(f32, f32, f32);

/* Shows each reward set in the func_0046A350 mask in turn: slides the panel in, enlarges and
   fades its icon, holds, then slides it out. */
void func_004B31D0(void) {
    s32 mask;
    f32 sp0;
    f32 sp4;
    u8 *reward;
    f32 icon_size;

    mask = func_0046A350() & 0x6DF4;
    if (mask == 0) {
        results_screen_state.f0 += 1;
        results_screen_state.f160 = 0;
        return;
    }

    while (((mask >> results_screen_state.f80) ^ 1) & 1) {
        results_screen_state.f80 += 1;
        if (results_screen_state.f80 >= 0x10) {
            results_screen_state.f80 = 0;
            results_screen_state.f0 += 1;
            D_00221738 = 0;
            D_0021F7C8 = 0;
            return;
        }
    }

    gui_element_get_position(ui_id_offset(&D_00221748, 0x2E), &sp0, &sp4);
    sp0 -= 0.5f;
    if (D_0021F7C8 == 0) {
        D_0021F7C8 = 1;
        reward = func_004FBF90(6, results_screen_state.f80);
        gui_element_set_text(ui_id_offset(&D_00221748, 0x3A), text_get(*(s32 *)(reward + 0x14)));
        gui_element_set_size(ui_id_offset(&D_00221748, 0x35), 0.11f, 0.11f * 1.33333f);
        gui_element_set_image_index(ui_id_offset(&D_00221748, 0x35), 0x7548);
        gui_element_set_color(ui_id_offset(&D_00221748, 0x35), 0x80D0D0D0);
        gui_element_set_alpha(ui_id_offset(&D_00221748, 0x35), 1.0f);
        sp0 = -0.75f;
        gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), -0.25f, sp4);
        gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 1.25f, sp4);
        if (results_screen_state.f174 != 0) {
            func_00499CE0(results_screen_state.f174);
        }
        results_screen_state.f174 = func_00499CA0(D_001CE0D8[*(s32 *)(reward + 0x10)], -1);
        gui_element_set_image_index(ui_id_offset(&D_00221748, 0x34), 1);
        func_00506120(ui_id_offset(&D_00221748, 0x34), results_screen_state.f174);
    }

    switch (D_00221738) {
        case 0:
            func_00497980(0x2B);
            D_00221738 += 1;
            /* fallthrough */
        case 1:
            if (math_approach_fraction(&sp0, 0.0f, 0.0f, 0.05f) != 0.0f) {
                gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), sp0 + 0.5f, sp4);
                gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 0.5f - sp0, sp4);
                return;
            }
            func_00497980(0x36);
            results_screen_state.f7C = 0x3C;
            D_00221738 += 1;
            return;

        case 2:
            func_00497980(0x2C);
            gui_element_set_image_index(ui_id_offset(&D_00221748, 0x35), 0x7549);
            gui_element_set_color(ui_id_offset(&D_00221748, 0x35), 0x80D0D0D0);
            D_00221738 += 1;
            /* fallthrough */
        case 3:
            if (math_approach_fraction(&D_0022173C.value, 1.0f, 0.0f, 0.05f) != 0.0f) {
                icon_size = lerp_float(0.11f, 0.3f, D_0022173C.value);
                gui_element_set_size(ui_id_offset(&D_00221748, 0x35), icon_size, icon_size * 1.33333f);
                gui_element_set_alpha(ui_id_offset(&D_00221748, 0x35), 1.0f - D_0022173C.value);
                return;
            }
            results_screen_state.f7C = 0x3C;
            D_00221738 += 1;
            return;

        case 4:
            func_00497980(0x2D);
            D_00221738 += 1;
            /* fallthrough */
        case 5:
            if (math_approach_fraction(&sp0, 0.75f, 0.0f, 0.05f) != 0.0f) {
                gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), sp0 + 0.5f, sp4);
                gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 0.5f - sp0, sp4);
                return;
            }
            D_0022173C.value = 0.0f;
            D_00221738 = 0;
            D_0021F7C8 = 0;
            results_screen_state.f80 += 1;
            return;
    }
}
