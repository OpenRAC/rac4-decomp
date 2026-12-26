/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { u8 pad0[8]; s32 heap; } Node;
typedef struct {
    u8 pad0[0x10]; s32 is_selectable; u8 pad14[0x80-0x14];
    Node *context; u8 pad84[0xBC-0x84]; s32 visible_row_count;
    u8 padC0[0xC4-0xC0]; s32 row_count; u8 padC8[0xCC-0xC8]; s32 rows;
    u8 padD0[0xD4-0xD0]; s32 fD4;
} GridTag;
extern s32 heap_free(s32, s32);
/* Empties the object: clears +0x10 and, when the count at +0xC4 is positive, the count and
   related words. Returns 1. */
s32 grid_tag_free_data(GridTag *self) {
    s32 i, n;
    self->is_selectable = 0;
    i = 0;
    n = self->row_count;
    if (n > 0) {
        do {
            heap_free(self->context->heap, ((s32 *)self->rows)[i]);
            i++;
            n = self->row_count;
        } while (i < n);
    }
    if (self->row_count > 0) {
        heap_free(self->context->heap, self->rows);
        self->rows = 0;
        heap_free(self->context->heap, self->fD4);
        self->fD4 = 0;
        self->row_count = 0;
        self->visible_row_count = 0;
    }
    return 1;
}
