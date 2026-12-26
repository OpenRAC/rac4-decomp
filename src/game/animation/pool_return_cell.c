#include "common.h"
#include "names/game.h"

typedef struct CellPool {
    u8 f00[0x10];
    s32 used_count;
    void *free_list;
} CellPool;

// Publishes arg0's old chain tail to *arg1, links arg1 in as arg0's new tail, and drops arg0's counter by one.
void pool_return_cell(CellPool *arg0, void **arg1) {
    *arg1 = arg0->free_list;
    arg0->free_list = arg1;
    arg0->used_count = arg0->used_count - 1;
}
