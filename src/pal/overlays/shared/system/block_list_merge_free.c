#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x2];
    s16 size;
    u8 used;
    u8 next;
    u8 pad6[0x2];
} Block;

extern s32 block_list_head;
extern s32 block_node_free_head;
extern Block block_nodes[];

static inline void merge(Block *first, Block *last, s32 idx, s32 size) {
    s32 next;

    if (first->next != idx) {
        first->size = size;
        next = first->next;
        first->next = last->next;
        last->next = block_node_free_head;
        block_node_free_head = next;
    }
}

/* Walks the block list from `block_list_head`, merges each run of free blocks into its first one and frees the rest to `block_node_free_head` */
void block_list_merge_free(void) {
    Block *block;
    Block *previous;
    Block *run_start;
    s32 in_run;
    s32 index;
    s32 run_size;

    block = NULL;
    index = block_list_head;
    in_run = 0;
    while (index != 0xFF) {
        previous = block;
        block = &block_nodes[index];
        if (in_run) {
            if (block->used != 0) {
                merge(run_start, previous, index, run_size);
                in_run = 0;
            } else {
                run_size += block->size;
            }
        } else if (block->used == 0) {
            run_size = block->size;
            run_start = block;
            in_run = 1;
        }
        index = block->next;
    }
    if (in_run) {
        merge(run_start, block, index, run_size);
    }
}
