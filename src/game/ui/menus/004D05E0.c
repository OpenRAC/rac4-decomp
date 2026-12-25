#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
} Sub4D05E0;

typedef struct {
    u8 pad0[0x70];
    Sub4D05E0 *f70;
} Obj4D05E0;

extern u8 D_003D9B68[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_0021DE32;
extern u8 D_0021DE33;

extern s32 func_004983E0(void);
extern void func_004D0038(void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 text_get(s32);
extern void gui_element_set_text(s32, s32);
extern s32 func_00498918(s32, s32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern void gui_element_set_visible(s32, s64);

/* Steps the color option and redraws the two color swatches, showing either the value text or
   the swatches depending on the values and game mode. */
void func_004D05E0(Obj4D05E0 *arg0, s32 arg1) {
    s32 a, b, c;
    s32 flag;

    {
        void *p = D_003D9B68;
        if (is_online_game != 0 || D_0021EDD8 != 1 || func_004983E0() == 0) {
            func_004D0038(arg0, arg1);
        } else {
            func_004D0038(p, arg1);
        }
    }
    {
        s32 id = ui_id_offset(&arg0->f70->f4, 2);
        gui_element_set_text(id, text_get(0x1BA));
    }
    a = func_00498918(D_0021DE32 - 1, 1);
    b = func_00498918(D_0021DE32 - 1, 0);
    c = func_00498918(D_0021DE32 - 1, 2);
    gui_element_set_corner_colors(ui_id_offset(&arg0->f70->f4, 9), a, b, b, c);
    a = func_00498918(D_0021DE33 - 1, 1);
    b = func_00498918(D_0021DE33 - 1, 0);
    c = func_00498918(D_0021DE33 - 1, 2);
    gui_element_set_corner_colors(ui_id_offset(&arg0->f70->f4, 6), a, b, b, c);

    flag = (D_0021DE32 == 0);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        if (D_0021DE33 != 0) {
            flag = 0;
        }
    }
    gui_element_set_visible(ui_id_offset(&arg0->f70->f4, 2), flag);
    gui_element_set_visible(ui_id_offset(&arg0->f70->f4, 7), !flag);
    {
        s32 id = ui_id_offset(&arg0->f70->f4, 4);
        s64 show = 0;
        s32 t;
        if (flag == 0 && is_online_game == 0) {
            show = (t = D_0021EDD8 == 1);
        }
        gui_element_set_visible(id, show);
    }
}
