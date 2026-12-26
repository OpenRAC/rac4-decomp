#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Initialize elements and return indexed element
extern void *block_pool_init(void *);
extern s32 gui_block_pools[];

// This global is accessed via gp offset
static s32 gui_pools_constructed = 0;

/* Returns block pool index of the five GUI memory pools, constructing all five on the first call. */
void *gui_pool_get(s32 index) {
    void *var_s1;
    s32 var_s0;
    
    if (gui_pools_constructed == 0) {
        var_s1 = &gui_block_pools[0];
        var_s0 = 4;
        do {
            var_s0 -= 1;
            block_pool_init(var_s1);
            var_s1 = (u8 *)var_s1 + 0x1C;
        } while (var_s0 != -1);
        gui_pools_constructed = 1;
    }
    
    return (void *)((index * 0x1C) + (s32)&gui_block_pools[0]);
}
