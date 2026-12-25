/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct ScreenState {
    s32 state;
    s32 flags;
    s32 timer;
    u8 unkC[0x4C8 - 0xC];
    u8 list[0x534 - 0x4C8];
} ScreenState;

extern ScreenState D_0030A6F0[];
extern s32 arena_menu_page;
extern s32 gui_context_current(void);
extern void func_004BB460(void);
extern void func_004BB718(void);
extern s32 func_00453CE8(s32 *);
extern void func_005014B0(s32 *a0);
extern s32 func_0044B728(f32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void func_004BD3A0(void);
extern void func_004BDF28(void);
extern s32 ui_list_update(void *);
extern void func_004BBAE8(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the challenge screen: handles input, runs the fade-out before closing,
   redraws the parts flagged dirty and updates the list. */
void func_004BC100(s32 *screen)
{
    ScreenState *menu = &D_0030A6F0[gui_context_current()];

    switch (menu->state) {
    case 0:
        menu->state = 1;
        break;
    case 1:
        func_004BB460();
        func_004BB718();
        break;
    case 2:
        if (func_00453CE8(&menu->timer)) {
            func_005014B0(screen);
        } else {
            func_0044B728(0.05f);
            gui_element_set_alpha(arena_menu_page, unit_ratio(menu->timer, 10.0f, 20.0f));
        }
        break;
    }
    if (menu->flags & 2)
        func_004BD3A0();
    if (menu->flags & 1)
        func_004BDF28();
    ui_list_update(menu->list);
    if (menu->flags & 4)
        func_004BBAE8();
}
