#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 _p10[0x54];
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
} Type2;

extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004CCA00(s32 arg0);
extern s32 func_004CCBE8(s32 arg0);
extern s32 func_004CCDA0(s32 arg0);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 func_00506120(u32 id, u32 value);
extern Type2 D_001CDDF0[];
extern s32 item_select_gui;
extern Type1 item_select_screens[];

/* Shows the name, description and picture of the selected item and clears dirty bit 1. */
void func_004CBFB0(void) {
    Type1 *e = &item_select_screens[gui_context_current()];
    Type2 *d;

    if (e->f4 < 0) {
        return;
    }
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x25), (const char *)func_004CCBE8(e->f4));
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x26), (const char *)func_004CCA00(e->f4));
    d = &D_001CDDF0[func_004CCDA0(e->f4)];
    if (e->fC != 0) {
        func_00499CE0(e->fC);
        e->fC = 0;
    }
    e->fC = func_00499CA0(d, -1);
    func_00506120(ui_id_offset(&item_select_gui, 0xF), e->fC);
    e->f8 &= ~1;
}
