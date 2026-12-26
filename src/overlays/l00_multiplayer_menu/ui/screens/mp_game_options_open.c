#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7;
} Ptr8;

typedef struct {
    u8 pad0[0x20];
    void (*m20)(void*, s32, s32);
    u8 pad24[0x30];
    void (*m54)(void*, s32);
    void (*m58)(void*, s32, f32, f32);
    u8 pad5C[4];
    void (*m60)(void*, s32, s32);
    u8 pad64[0xC8];
    s32 (*m12C)(void*, s32, ...);
} VTable;

typedef struct {
    u8 pad0[0x58];
    VTable* vtable;
} Obj;

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    Pair items[2];
} Pair2;

typedef struct {
    u8 pad0[0xB0];
    Obj* fB0;
    Obj* fB4;
    Obj* fB8;
    Obj* fBC;
    Obj* fC0;
    Obj* fC4;
    Obj* fC8;
    Obj* fCC;
    Obj* fD0;
    Obj* fD4;
    Obj* fD8;
    Obj* fDC;
    Obj* fE0;
    Obj* fE4;
    Obj* fE8;
    Obj* fEC;
    Obj* fF0;
    Obj* fF4;
    Obj* fF8;
    Obj* fFC;
    Obj* f100;
    Obj* f104;
    Obj* f108;
    Obj* f10C;
    Obj* f110;
    Obj* f114;
    Obj* f118;
    Obj* f11C;
    Obj* f120;
    Obj* f124;
    Obj* f128;
    Obj* f12C;
    Obj* rule_row_list;
    Obj* f134;
    Obj* f138;
    Obj* f13C;
    Obj* f140;
    Obj* f144;
    Obj* f148;
    Obj* f14C;
    u8 pad150[0xF0];
    s32 element_id_base;
} MpGameOptions;

extern Pair2 mp_game_options_prompts;

extern void mp_screen_setup_frame(void*, s32, u32);
extern void mp_screen_start_widgets(void*);
extern s32 gui_element_set_text_level(s32, s32);
extern void mp_screen_set_selection(void*, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void mp_game_options_set_rows(void*);
extern void mp_game_options_update_map_preview(void*);
extern void mp_game_options_update_option_state(void*);

/* Opens the game rules screen: sets its title and footer texts, puts every row in its starting
   state and animation, and refreshes the rows from the current mode and map. */
void mp_game_options_open(MpGameOptions* menu) {
    Pair2 prompts;
    s32 i;
    u32 prompt;
    Obj** rows;

    mp_screen_setup_frame(menu, 0x2D, 0xFFFFFFFFU);
    mp_screen_start_widgets(menu);

    prompts = mp_game_options_prompts;
    for (prompt = 0; prompt < 2; prompt++) {
        gui_element_set_text_level(menu->element_id_base | prompts.items[prompt].a, prompts.items[prompt].b);
    }

    mp_screen_set_selection(menu, 0x20, 0);

    menu->f134->vtable->m20(menu->f134, 4, 0);
    menu->f138->vtable->m20(menu->f138, 4, 0);
    menu->f13C->vtable->m20(menu->f13C, 4, 0);
    menu->f140->vtable->m20(menu->f140, 2, 0);
    menu->f144->vtable->m20(menu->f144, 2, 0);
    menu->f148->vtable->m20(menu->f148, 2, 0);
    menu->f14C->vtable->m20(menu->f14C, 2, 0);
    menu->fB0->vtable->m20(menu->fB0, 1, 0);
    menu->fB4->vtable->m20(menu->fB4, 1, 0);

    rows = &menu->fBC;
    for (i = 0x1C; i >= 0; i--) {
        rows[0]->vtable->m54(rows[0], 0);
        rows[0]->vtable->m60(rows[0], 0x40, 1);
        rows++;
    }

    menu->fB8->vtable->m58(menu->fB8, 1, 0.25f, 0.0f);
    menu->fBC->vtable->m58(menu->fBC, 1, 0.25f, 0.0f);
    menu->fC4->vtable->m58(menu->fC4, 1, 0.25f, 0.0f);
    menu->fC8->vtable->m58(menu->fC8, 1, 0.25f, 0.0f);
    menu->fCC->vtable->m58(menu->fCC, 1, 0.25f, 0.0f);
    menu->f118->vtable->m58(menu->f118, 1, 0.25f, 0.0f);
    menu->fF8->vtable->m58(menu->fF8, 1, 0.25f, 0.0f);
    menu->fFC->vtable->m58(menu->fFC, 1, 0.25f, 0.0f);
    menu->f128->vtable->m58(menu->f128, 1, 0.25f, 0.0f);

    gui_element_set_visible(menu->element_id_base | 0x18, 0);
    gui_element_set_visible(menu->element_id_base | 0x19, 0);
    gui_element_set_visible(menu->element_id_base | 0x17, 0);

    menu->fDC->vtable->m20(menu->fDC, 0, 0);
    menu->fE0->vtable->m20(menu->fE0, 0, 0);
    menu->fE4->vtable->m20(menu->fE4, 0, 0);
    menu->fE8->vtable->m20(menu->fE8, 0, 0);
    menu->fEC->vtable->m20(menu->fEC, 0, 0);
    menu->fF0->vtable->m20(menu->fF0, 0, 0);
    menu->fF4->vtable->m20(menu->fF4, 0, 0);
    menu->fF8->vtable->m20(menu->fF8, 0, 0);
    menu->fFC->vtable->m20(menu->fFC, 0, 0);
    menu->f100->vtable->m20(menu->f100, 0, 0);
    menu->f104->vtable->m20(menu->f104, 0, 0);
    menu->f108->vtable->m20(menu->f108, 0, 0);
    menu->f10C->vtable->m20(menu->f10C, 0, 0);
    menu->f110->vtable->m20(menu->f110, 0, 0);
    menu->f114->vtable->m20(menu->f114, 0, 0);
    menu->f118->vtable->m20(menu->f118, 0, 0);
    menu->f11C->vtable->m20(menu->f11C, 0, 0);
    menu->f120->vtable->m20(menu->f120, 0, 0);
    menu->f124->vtable->m20(menu->f124, 0, 0);
    menu->f128->vtable->m20(menu->f128, 0, 0);
    menu->f12C->vtable->m20(menu->f12C, 0, 0);
    menu->fC0->vtable->m20(menu->fC0, 0, 0);

    menu->rule_row_list->vtable->m12C(menu->rule_row_list, 8, (Ptr8){
        menu->fB8, menu->fBC, menu->fC4, menu->fC8,
        menu->fCC, menu->fD0, menu->fD4, menu->fD8
    });

    mp_game_options_set_rows(menu);
    mp_game_options_update_map_preview(menu);
    mp_game_options_update_option_state(menu);

    gui_element_set_visible(menu->element_id_base | 0x40, 0);
    gui_element_set_visible(menu->element_id_base | 0x36, 0);
}
