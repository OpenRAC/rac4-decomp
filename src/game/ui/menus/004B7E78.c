#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

typedef struct Type2 {
    void (*fn)(s32);
    s32 pad[4];
} Type2;

extern void func_00497628(s32 *current, s32 count, void (*predicate)(void));
extern s32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_0049C290(s32 param, s32 count);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004B8928(void);
extern void func_004B89E0(void);
extern void func_004B8C50(void);
extern void func_004B8908(void);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 func_00506120(u32 id, u32 value);

extern Type2 D_003D9380[];
extern u8 D_001CDAA0[];
extern s32 options_menu_page;
extern Type1 D_0030A160[];

/* Builds the six-tab options page for the current player: creates it, loads its two images, lets
   every tab draw itself, selects the first enabled tab and sets up the page's selector and
   buttons. */
void func_004B7E78(void) {
    s32 player;
    Type1 *state;
    s32 page;

    player = gui_context_current();
    state = &D_0030A160[player];
    func_004B8C50();
    state->f8 = func_00499CA0(D_001CDAA0, -1);
    gui_element_set_image_index(ui_id_offset(&options_menu_page, 1), 1);
    func_00506120(ui_id_offset(&options_menu_page, 1), state->f8);
    state->fC = func_00499CA0(D_001CDAA0 + 0x18, -1);
    gui_element_set_image_index(ui_id_offset(&options_menu_page, 2), 1);
    func_00506120(ui_id_offset(&options_menu_page, 2), state->fC);
    state->f0 = 1;
    state->f4 = 0;
    do {
        func_004B8928();
        D_003D9380[state->f4].fn(0);
        state->f4++;
    } while (state->f4 < 6);
    func_00497628(&state->f4, 6, func_004B8908);
    func_0049D170(player, 0, ui_id_offset(&options_menu_page, 0x10));
    func_0049D280(player, 1);
    page = options_menu_page;
    func_0049C400(player, 0, page, ui_id_offset(&options_menu_page, 0x10), 0);
    func_0049C290(player, 1);
    func_004B89E0();
}
