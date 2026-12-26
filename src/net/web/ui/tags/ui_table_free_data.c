/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[8]; s32 heap; } Ctx;
typedef struct { char _p0[0x10]; s32 f10; } Sub;
typedef struct {
    char _p0[0x80];
    Ctx *context;
    char _p84[0x4C];
    s32 fD0;
    char _pD4[4];
    Sub *fD8;
    char _pDC[0x14];
    s32 fF0;
    char _pF4[0x8C];
    s32 timer;
} Obj;
extern void grid_tag_free_data(Obj *);
extern void timer_delete(s32, s32);
s32 heap_free(s32, s32);
/* Empties the table and frees its heap blocks, including the player record, then releases the
   object at +0x180. */
void ui_table_free_data(Obj *table) {
    grid_tag_free_data(table);
    heap_free(table->context->heap, table->fD0);
    if (table->fF0 != 0) {
        heap_free(table->context->heap, table->fF0);
    }
    if (table->fD8 != 0) {
        if (table->fD8->f10 != 0) {
            heap_free(table->context->heap, table->fD8->f10);
        }
        heap_free(table->context->heap, (s32)table->fD8);
    }
    if (table->timer != 0) {
        timer_delete(table->timer, 3);
    }
}
