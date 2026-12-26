/* C adapted from rac4-decomp func_003E6F80 (commit 5d517a2) */
#include "common.h"
#include "names/game.h"

extern void gui_pool_record_init(void *, s32, s32, s32);
extern s32 gui_pool_get(s32);
/* Attaches GUI pool index to the manager and initializes it over a buffer of buffer_size bytes (at most
   0x31FFF) with blocks of block_size bytes (below 600); returns 0 when the arguments are out of range
   or the pool is already set. */
s32 gui_manager_init_pool(void *manager, s32 index, s32 buffer_size, s32 buffer, s32 block_size) {
    s32 var1;

    if ((buffer != 0) && (block_size < 0x258)) {
        if (buffer_size <= 0x31FFF) {
            var1 = index * 4;
            if ((*(s32 *)((u8 *)((*(s32 *)((u8 *)manager + 4)) + var1) + 0x18)) == 0) {
                (*(s32 *)((u8 *)((*(s32 *)((u8 *)manager + 4)) + var1) + 0x18)) = gui_pool_get(index);
                gui_pool_record_init((void *)gui_pool_get(index), block_size, buffer, buffer_size);
                return 1;
            }
            goto L1;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return 0;
    }
L1:
    return 0;
}
