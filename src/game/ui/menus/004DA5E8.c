#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0xC];
} Entry40C;

typedef struct {
    u8 pad0[0x54];
    s32 f54;
} Sub130C;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x404];
    Entry40C f40C[0x40];
    u8 padD0C[0x600];
    Sub130C f130C;
} Struct321B98;

extern void func_0049C290(s32 param, s32 count);
extern void func_004A1170(void *arg0);
extern void ui_list_set_selected(void *list, s32 index);
extern void ui_list_insert_row(void *arg0, s32 arg1, s32 arg2);
extern s32 func_004E6048(void *arg0, s32 arg1, s32 arg2, s32 arg3);

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Struct321B98 D_321B98;

/* Rebuilds the list in D_321B98.f130C from entries fetched via func_004E6048 and updates status flags. */
void func_004DA5E8(void) {
    Sub130C *list = &D_321B98.f130C;
    s32 saved;
    s32 count;
    s32 i;

    saved = list->f54;
    func_004A1170(list);
    count = func_004E6048(D_321B98.f40C, 0x40, 0, 1);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            if (D_321B98.f40C[i].f14 != 0x30EB || (is_online_game == 0 && D_0021EDD8 == 1)) {
                ui_list_insert_row(&D_321B98.f130C, (s32)&D_321B98.f40C[i], -1);
            }
        }
        if (saved > count - 1) {
            saved = count - 1;
        }
        if (saved < 0) {
            saved = 0;
        }
        ui_list_set_selected(&D_321B98.f130C, saved);
        func_0049C290(0, 1);
    } else {
        func_0049C290(0, 0);
    }
    D_321B98.f4 &= ~1;
    D_321B98.f4 |= 2;
}
