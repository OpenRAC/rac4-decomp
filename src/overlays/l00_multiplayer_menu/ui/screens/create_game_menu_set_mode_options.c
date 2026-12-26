#include "common.h"
#include "names/levels.h"

typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C; } T16;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38; } T15;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } T14;

typedef s32 (*Fn)();

typedef struct {
    u8 p0[0x24];
    void (*f24)(void *, s32, s32);
    u8 p28[0x88 - 0x28];
    Fn f88;
    u8 p8C[4];
    Fn f90;
    u8 p94[0x10];
    Fn fA4;
    Fn fA8;
    u8 pAC[0x80];
    s32 (*f12C)(void *, s32, ...);
} Type2;

typedef struct {
    u8 p0[0x58];
    Type2 *vt;
} ModeOptionWidget;

typedef struct {
    u8 p0[0xB8];
    s32 widgets[0x20];
    ModeOptionWidget *option_table;
} CreateGameMenuOptions;

extern u8 D_00220A60;

/* Fills the option table of the create game screen with the widgets that belong to the selected
   game mode (0 to 4), keeping its selection and scroll values. */
void create_game_menu_set_mode_options(CreateGameMenuOptions *menu) {
    ModeOptionWidget *o;
    ModeOptionWidget *t;
    s32 game_mode;
    s32 selection;
    s32 scroll;

    game_mode = ((ModeOptionWidget *)menu->widgets[1])->vt->fA8((ModeOptionWidget *)menu->widgets[1]);
    selection = menu->option_table->vt->fA8(menu->option_table);
    scroll = menu->option_table->vt->f90(menu->option_table);
    if (game_mode == 0) {
        menu->option_table->vt->f12C(menu->option_table, 0x10, (T16){
            menu->widgets[0], menu->widgets[1], menu->widgets[2], menu->widgets[3], menu->widgets[5], menu->widgets[6], menu->widgets[7], menu->widgets[8], menu->widgets[9], menu->widgets[10], menu->widgets[11], menu->widgets[12], menu->widgets[13], menu->widgets[14], menu->widgets[15], menu->widgets[16]
        });
    } else if (game_mode == 1) {
        menu->option_table->vt->f12C(menu->option_table, 0x10, (T16){
            menu->widgets[0], menu->widgets[1], menu->widgets[2], menu->widgets[3], menu->widgets[5], menu->widgets[6], menu->widgets[7], menu->widgets[8], menu->widgets[9], menu->widgets[10], menu->widgets[4], menu->widgets[24], menu->widgets[25], menu->widgets[26], menu->widgets[27], menu->widgets[28]
        });
        if (D_00220A60 != 0) {
            t = (ModeOptionWidget *)menu->widgets[26];
            t->vt->f24(t, 3, 0);
        }
    } else if (game_mode == 2) {
        o = menu->option_table;
        o->vt->f12C(o, 0xE, (T14){
            menu->widgets[0], menu->widgets[1], menu->widgets[2], menu->widgets[3], menu->widgets[5], menu->widgets[6], menu->widgets[7], menu->widgets[8], menu->widgets[9], menu->widgets[10], menu->widgets[4], menu->widgets[29], menu->widgets[30], menu->widgets[31]
        });
    } else if (game_mode == 3) {
        o = menu->option_table;
        o->vt->f12C(o, 0xF, (T15){
            menu->widgets[0], menu->widgets[1], menu->widgets[2], menu->widgets[3], menu->widgets[5], menu->widgets[6], menu->widgets[7], menu->widgets[8], menu->widgets[9], menu->widgets[10], menu->widgets[4], menu->widgets[20], menu->widgets[21], menu->widgets[22], menu->widgets[23]
        });
    } else if (game_mode == 4) {
        o = menu->option_table;
        o->vt->f12C(o, 0xE, (T14){
            menu->widgets[0], menu->widgets[1], menu->widgets[2], menu->widgets[3], menu->widgets[5], menu->widgets[6], menu->widgets[7], menu->widgets[8], menu->widgets[9], menu->widgets[10], menu->widgets[4], menu->widgets[17], menu->widgets[18], menu->widgets[19]
        });
        if (D_00220A60 != 0) {
            t = (ModeOptionWidget *)menu->widgets[19];
            t->vt->f24(t, 3, 0);
        }
    }
    menu->option_table->vt->fA4(menu->option_table, selection);
    menu->option_table->vt->f88(menu->option_table, scroll);
}
