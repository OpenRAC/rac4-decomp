#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Initialize elements and return indexed element
extern void *func_00510A98(void *);
extern s32 D_335DC8[];

// This global is accessed via gp offset
static s32 gui_pools_constructed = 0;

/* Returns block pool index of the five GUI memory pools, constructing all five on the first call. */
void *gui_pool_get(s32 index) {
    void *var_s1;
    s32 var_s0;
    
    if (gui_pools_constructed == 0) {
        var_s1 = &D_335DC8[0];
        var_s0 = 4;
        do {
            var_s0 -= 1;
            func_00510A98(var_s1);
            var_s1 = (u8 *)var_s1 + 0x1C;
        } while (var_s0 != -1);
        gui_pools_constructed = 1;
    }
    
    return (void *)((index * 0x1C) + (s32)&D_335DC8[0]);
}
