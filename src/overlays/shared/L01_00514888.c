#include "common.h"
#include "names/levels.h"

extern void ui_player_open_menu_page(s32, s32);

typedef struct L01_Type1 L01_Type1;
typedef s32 (*L01_vtbl_fn)(L01_Type1 *);

struct L01_Type1 {
    s32 f00[5];
    L01_Type1 *f14;
    s32 f18[13];
    L01_vtbl_fn f4C;
};

/* Calls the object's virtual slot 0x4C and passes the result to `ui_player_open_menu_page` with code 0xF. */
void func_L01_00514888(s32 arg0, s32 arg1, L01_Type1 *arg2) {
    ui_player_open_menu_page(arg2->f14->f4C(arg2), 0xF);
}
