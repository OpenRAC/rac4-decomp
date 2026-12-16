/* PAL SCES_532.85 near miss. BYTES 29/384 (17 words differ).
 * First differing words at +0x38, +0x3C, +0x60, +0x68.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_004C0708 nonmatching/pal/game/func_004C0708.c --diff
 */
#include "common.h"
typedef struct {
    u8 used, pad, active, pad3;
    s32 id, type;
} Item;
typedef struct {
    u8 pad[8];
    Item *item;
    u8 rest[12];
} Row;
typedef struct {
    u8 pad[0x34];
    Row *rows;
    u8 rest[0x18];
    s32 count, selected;
} List;
typedef struct {
    u8 pad[0x1EC];
    List list;
    u8 rest[0x14];
} Screen;
extern Screen D_0030B358[];
extern s32 D_0021F218, D_0021DE98;
extern s32 func_00506BB8(void);
extern s32 func_004C0888(s32);
extern s32 func_004BFE48(s32);
s32 func_004C0708(void) {
    s32 result = -1;
    Screen *s = &D_0030B358[func_00506BB8()];
    s32 id = func_004C0888(D_0021F218);
    s32 i, j, first;
    List *list;
    Row *row;
    Item *item;
    if (D_0021DE98 == 1 || D_0021DE98 == 21) {
        s32 mode = func_004BFE48(id);
        list = &s->list;
        if (mode) {
            first = 1;
            for (i = 0; i < list->count; i++) {
                j = i;
                if (j < 0 && (j = list->selected) < 0)
                    row = NULL;
                else
                    row = &list->rows[j];
                item = row->item;
                if (item->active && !item->used && first) {
                    result = i;
                    first = 0;
                }
            }
        } else {
            for (i = 0; i < list->count; i++) {
                j = i;
                if (j < 0 && (j = list->selected) < 0)
                    row = NULL;
                else
                    row = &list->rows[j];
                item = row->item;
                if (item->type == 1 && item->id == id)
                    result = i;
            }
        }
    }
    return result;
}
