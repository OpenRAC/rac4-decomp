/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern s32 func_0044B080(f32);
extern s32 timer_tick(s32 *);
extern s32 ui_list_update(void *);
extern void func_004BD8E0(void);
extern void func_004BE068(void);
extern void func_004BE878(void);
extern void func_004BFB88(void);
extern void func_004C1068(void);
extern void func_005014B0(s32 *a0);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern s32 star_map_page;
extern u8 D_0030B358[];

/* Per-frame update of the star map: runs input, the fade before closing and the redraws flagged
   in the record. */
void func_004BD780(s32 *screen) {
    s32 *menu = (s32 *)(D_0030B358 + gui_context_current() * 0x258);

    switch (menu[0]) {
    case 1:
        func_004BD8E0();
        func_004BE068();
        break;
    case 0:
        menu[0] = 1;
        break;
    case 2:
        if (timer_tick(menu + 3) != 0) {
            func_005014B0(screen);
        } else {
            f32 t;
            f32 ten;
            func_0044B080(0.1f);
            ten = 10.0f;
            t = (f32)menu[3] - 20.0f;
            t = t / ten;
            gui_element_set_alpha(star_map_page, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (menu[1] & 2) {
        func_004BE878();
    }
    if (menu[1] & 4) {
        func_004BFB88();
    }
    ui_list_update(menu + 0x7B);
    if (menu[1] & 1) {
        func_004C1068();
    }
}
