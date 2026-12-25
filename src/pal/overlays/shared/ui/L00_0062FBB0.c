#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u32 f24;
} Type1;

extern Type1 D_0030DA30;
extern s32 is_multiplayer;
extern s32 D_0021EE58;

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_text_level(s32 handle, u32 value);
extern s32 func_L00_0069C530(s32 handle, float *a, float *b);
extern s32 gui_element_set_y_level(u32 id, f32 value);
extern s32 func_L00_006A1230(s32 handle, f32 a, f32 b);
extern void func_L00_00625838(s32 param_a, s32 param_b, s32 source);

/* Under context 4, sets bit 2 and timer f1C of D_0030DA30 (300 when time < 0), sets handle 0xE0002 to value and places it; restores the context. */
void func_L00_0062FBB0(u32 value, s32 time) {
    s32 saved;
    f32 x;
    f32 y;

    saved = gui_context_current();
    gui_context_select(4);
    D_0030DA30.f24 |= 2;
    if (time < 0) {
        time = 300;
    }
    D_0030DA30.f1C = time;
    gui_element_set_text_level(0xE0002, value);
    x = 0.0f;
    y = 0.0f;
    func_L00_0069C530(0xE0002, &x, &y);
    if (is_multiplayer == 0 && D_0021EE58 == 1) {
        gui_element_set_y_level(0xE0002, 0.5f);
    } else {
        gui_element_set_y_level(0xE0002, 0.95f - y * 0.5f);
    }
    func_L00_006A1230(0xE0002, 0.40625f, y);
    if (D_0030DA30.f20 != 0) {
        func_L00_00625838(4, 0, 0xE0002);
    }
    gui_context_select(saved);
}
