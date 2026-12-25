/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Strong table definition in L41_0040F068.c. */
s32 D_L41_00221360[4] __attribute__((weak)) = {6, 9, 8, 7};

extern s32 *hero_count_ptr;
extern s32 D_L41_00381538[];
extern s32 D_L41_00381550[];
extern f32 D_L41_00381580[];
extern f32 D_L41_003815B0[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
/* PAL wrappers forward the slot index and widget group in a0. */
extern s32 func_L00_005C9620(s32);
extern void func_L00_006A8F98(s32);
extern u32 func_L00_004F72B0(void);
extern s32 func_00502940(s32, s32, s32, s32, s32, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_00506E68(s32, u32);
extern s32 func_00505040(u32, s32);
extern s32 func_004A1720(u32);
extern s32 func_L00_0069F6B8(s32, f32, f32);
extern s32 func_L00_006A0070(s32, f32, f32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 func_L00_006A0520(s32, s32, s32);
extern s32 func_00505B70(s32, s32);
extern void func_L41_0040E218(s32, s32);

/* Builds the player's slot widgets in group 0xA0000 and the 0xA0001 label, then refreshes the four entries. */
void func_L41_0040EDE0__pal(s32 arg0)
{
    s32 saved;
    s32 index;
    s32 i;
    s32 j;

    saved = gui_context_current();
    gui_context_select(arg0);
    index = func_L00_005C9620(arg0);
    if (*hero_count_ptr >= 2 || index < 0) {
        index = 3;
    }
    func_L00_006A8F98(0xA0000);
    func_00502940(func_L00_004F72B0(), 0, D_L41_00381538[index], 1, 0, D_L41_00381550[index]);
    func_00506000(D_L41_00381550[index], 0);
    func_00506E68(0xA0000, D_L41_00381550[index]);
    for (i = 0; i < 4; i++) {
        func_00506000(D_L41_00381550[index] + D_L41_00221360[i], 0);
        func_00505040(D_L41_00381550[index] + D_L41_00221360[i], 1);
    }
    func_004A1720(0xA0001);
    func_L00_0069F6B8(0xA0001, 0.15f, D_L41_00381580[index] + 0.055f);
    func_L00_006A0070(0xA0001, D_L41_003815B0[index], D_L41_003815B0[index]);
    gui_element_set_color_level(0xA0001, 0xD0D0D0);
    func_00505040(0xA0001, 1);
    func_L00_006A0520(0xA0001, 3, 2);
    func_00506000(0xA0001, 0);
    func_00506E68(0xA0000, 0xA0001);
    for (j = 0; j < 4; j++) {
        func_L41_0040E218(arg0, j);
    }
    func_00505B70(6, 0xA0000);
    gui_context_select(saved);
}
