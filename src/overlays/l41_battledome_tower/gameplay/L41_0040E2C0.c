/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Strong table definition in L41_0040F068.c. */
s32 D_L41_002212B0[4] __attribute__((weak)) = {6, 9, 8, 7};

extern s32 *hero_count_ptr;
extern s32 D_L41_00381538[];
extern s32 D_L41_00381550[];
extern f32 D_L41_00381580[];
extern f32 D_L41_003815B0[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
/* PAL wrappers forward the slot index and widget group in a0. */
extern s32 func_L00_0061E468(s32);
extern void func_L00_0070A5F8(s32);
extern u32 func_L00_004F72B0(void);
extern s32 func_00502940(s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_group_append_element(s32, u32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_004A09E8(u32);
extern s32 func_L00_0069BED8(s32, f32, f32);
extern s32 func_L00_0069C890(s32, f32, f32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 func_L00_0069CD40(s32, s32, s32);
extern s32 func_00505B70(s32, s32);
extern void func_L41_0040E218(s32, s32);

/* Builds the player's slot widgets in group 0xA0000 and the 0xA0001 label, then refreshes the four entries. */
void func_L41_0040E2C0(s32 arg0)
{
    s32 saved;
    s32 index;
    s32 i;
    s32 j;

    saved = gui_context_current();
    gui_context_select(arg0);
    index = func_L00_0061E468(arg0);
    if (*hero_count_ptr >= 2 || index < 0) {
        index = 3;
    }
    func_L00_0070A5F8(0xA0000);
    func_00502940(func_L00_004F72B0(), 0, D_L41_00381538[index], 1, 0, D_L41_00381550[index]);
    gui_element_set_visible(D_L41_00381550[index], 0);
    gui_group_append_element(0xA0000, D_L41_00381550[index]);
    for (i = 0; i < 4; i++) {
        gui_element_set_visible(D_L41_00381550[index] + D_L41_002212B0[i], 0);
        gui_element_set_shadow(D_L41_00381550[index] + D_L41_002212B0[i], 1);
    }
    func_004A09E8(0xA0001);
    func_L00_0069BED8(0xA0001, 0.15f, D_L41_00381580[index] + 0.055f);
    func_L00_0069C890(0xA0001, D_L41_003815B0[index], D_L41_003815B0[index]);
    gui_element_set_color_level(0xA0001, 0xD0D0D0);
    gui_element_set_shadow(0xA0001, 1);
    func_L00_0069CD40(0xA0001, 3, 2);
    gui_element_set_visible(0xA0001, 0);
    gui_group_append_element(0xA0000, 0xA0001);
    for (j = 0; j < 4; j++) {
        func_L41_0040E218(arg0, j);
    }
    func_00505B70(6, 0xA0000);
    gui_context_select(saved);
}
