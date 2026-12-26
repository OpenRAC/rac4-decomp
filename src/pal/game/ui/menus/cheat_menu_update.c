#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 phase;
    u8 unknown4[4];
    u32 flags;
    u8 unknownC[0x12C];
    u8 list[0x6C];
} State;
extern State D_0031A960[];
extern u8 D_0021DEC1;
extern s32 D_00220A7C;
extern s32 gui_context_current_pal(void);
extern void gui_id_base_clear(void *);
extern void cheat_menu_handle_input(void);
extern void cheat_menu_clear_dirty_bit1(void);
extern void cheat_menu_clear_dirty_bit2(void);
extern void cheat_menu_update_highlight(void);
extern s32 ui_list_update(void *);

void cheat_menu_update(void *object)
{
    State *state = (State *)((u32)D_0031A960 + (u32)gui_context_current_pal() * 0x1A4);

    switch (state->phase) {
    case 1:
        state->phase = 0;
        D_00220A7C = -(s32)D_0021DEC1;
        break;
    case 2:
        gui_id_base_clear(object);
        D_00220A7C = -(s32)D_0021DEC1;
        break;
    case 0:
        cheat_menu_handle_input();
        break;
    }
    if (state->flags & 1) {
        cheat_menu_clear_dirty_bit1();
    }
    if (state->flags & 2) {
        cheat_menu_clear_dirty_bit2();
    }
    ui_list_update(state->list);
    if (state->flags & 4) {
        cheat_menu_update_highlight();
    }
}
