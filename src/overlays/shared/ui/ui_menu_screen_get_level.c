#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void func_L00_006224F0(void);
extern void func_L00_00622580(void);
extern void func_L00_00622650(void);

s32 D_0022261C = 0;
s32 D_00222620 = 0;
s32 D_00222624 = 0;
s32 D_00222628 = 0;
extern u8 D_0030CB60[];
extern u8 D_0030CB78[];
extern u8 D_0030CB90[];
extern u8 D_0030CBA8[];
extern WordTable4 level_menu_screen_table;

// On first use register the four blocks D_0030CB60, D_0030CB78, D_0030CB90 and
// D_0030CBA8 through `gui_screen_init` (with the callbacks func_L00_006224F0,
// func_L00_00622580, func_L00_00622650), each guarded by its own flag, then return word
// index of the table `level_menu_screen_table`.
s32 ui_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (D_0022261C == 0) {
        gui_screen_init(D_0030CB60, (void *)func_L00_006224F0, (void *)func_L00_00622580,
                      (void *)func_L00_00622650, 0, 0);
        D_0022261C = 1;
    }
    if (D_00222620 == 0) {
        gui_screen_init(D_0030CB78, (void *)func_L00_006224F0, (void *)func_L00_00622580,
                      (void *)func_L00_00622650, 0, 0);
        D_00222620 = 1;
    }
    if (D_00222624 == 0) {
        gui_screen_init(D_0030CB90, (void *)func_L00_006224F0, (void *)func_L00_00622580,
                      (void *)func_L00_00622650, 0, 0);
        D_00222624 = 1;
    }
    if (D_00222628 == 0) {
        gui_screen_init(D_0030CBA8, (void *)func_L00_006224F0, (void *)func_L00_00622580,
                      (void *)func_L00_00622650, 0, 0);
        D_00222628 = 1;
    }
    copy = level_menu_screen_table;
    return copy.f0[index];
}
