#include "common.h"
#include "names/game.h"

extern void func_00497980(s32);
extern void func_004A1310(void *);
extern void func_004A1358(void *);
extern s32 gui_context_current(void);
extern s32 D_322FC8[];

/* Moves the list selection of the model viewer (nonzero argument picks func_004A1358, zero
   func_004A1310), plays the move sound and marks dirty bit 2. */
void func_004DC570(s32 direction) {
    s32 *page;
    s32 *list;
    s32 row_count;

    page = (s32 *)((gui_context_current() * 0x168) + (s32)D_322FC8);
    list = (s32 *)((s32)page + 0xE4);
    row_count = *(s32 *)((s32)list + 0x50);

    if (row_count > 0) {
        if (direction != 0) {
            func_004A1358(list);
        } else {
            func_004A1310(list);
        }
        func_00497980(0);
        page[1] = page[1] | 2;
    }
}
