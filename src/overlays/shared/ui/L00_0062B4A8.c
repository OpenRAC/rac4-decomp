#include "common.h"
#include "names/game.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void hud_popup_build_ui(void);
extern void func_004A4578(void);
extern void hud_popup_update(void);

s32 D_0022268C = 0;
s32 D_00222690 = 0;
s32 D_00222694 = 0;
s32 D_00222698 = 0;
extern u8 D_0030D808[];
extern u8 D_0030D820[];
extern u8 D_0030D838[];
extern u8 D_0030D850[];
extern WordTable4 D_0021EF50;

// On first use register the four blocks D_0030D808, D_0030D820, D_0030D838 and
// D_0030D850 through `gui_screen_init` (with the callbacks `hud_popup_build_ui`,
// func_004A4578, `hud_popup_update`), each guarded by its own flag, then return word
// index of the table D_0021EF50.
s32 func_L00_0062B4A8(s32 index) {
    WordTable4 copy;
    if (D_0022268C == 0) {
        gui_screen_init(D_0030D808, (void *)hud_popup_build_ui, (void *)func_004A4578,
                      (void *)hud_popup_update, 0, 0);
        D_0022268C = 1;
    }
    if (D_00222690 == 0) {
        gui_screen_init(D_0030D820, (void *)hud_popup_build_ui, (void *)func_004A4578,
                      (void *)hud_popup_update, 0, 0);
        D_00222690 = 1;
    }
    if (D_00222694 == 0) {
        gui_screen_init(D_0030D838, (void *)hud_popup_build_ui, (void *)func_004A4578,
                      (void *)hud_popup_update, 0, 0);
        D_00222694 = 1;
    }
    if (D_00222698 == 0) {
        gui_screen_init(D_0030D850, (void *)hud_popup_build_ui, (void *)func_004A4578,
                      (void *)hud_popup_update, 0, 0);
        D_00222698 = 1;
    }
    copy = D_0021EF50;
    return copy.f0[index];
}
