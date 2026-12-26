#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 unknown0[0x14];
    s32 kind;
    u8 unknown18[0xC];
} Row;

typedef struct {
    u8 unknown0[0x54];
    s32 selected;
    u8 unknown58[8];
} List;

typedef struct {
    s32 f0;
    s32 flags;
    u8 unknown8[0x404];
    Row rows[0x40];
    u8 unknownD0C[0x600];
    List list;
} State;

extern State D_00321B98;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern void ui_list_clear_rows_ntsc(List *list);
extern s32 vendor_fill_item_list(void *rows, s32 max, s32 a2, s32 a3);
extern void ui_list_insert_row(void *list, s32 row, s32 slot);
extern void ui_list_set_selected(List *list, s32 index);
extern void ui_boxes_set_count_ntsc(s32 param, s32 count);

/* Refills the list from up to 0x40 rows, leaving out rows of kind 0x30EB unless `is_online_game` is 0 and D_0021EE58 is 1,
   restores the clamped selection and marks the state dirty. */
void skin_menu_fill_list(void) {
    List *list = &D_00321B98.list;
    s32 selected = list->selected;
    s32 count;
    s32 i;

    ui_list_clear_rows_ntsc(list);
    count = vendor_fill_item_list(D_00321B98.rows, 0x40, 0, 1);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            if (D_00321B98.rows[i].kind != 0x30EB || (is_online_game == 0 && D_0021EE58 == 1)) {
                ui_list_insert_row(&D_00321B98.list, (s32)&D_00321B98.rows[i], -1);
            }
        }
        if (count - 1 < selected) {
            selected = count - 1;
        }
        ui_list_set_selected(&D_00321B98.list, selected < 0 ? 0 : selected);
        ui_boxes_set_count_ntsc(0, 1);
    } else {
        ui_boxes_set_count_ntsc(0, 0);
    }
    D_00321B98.flags = (D_00321B98.flags & ~1) | 2;
}
