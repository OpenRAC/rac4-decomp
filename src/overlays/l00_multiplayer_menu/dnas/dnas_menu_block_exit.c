/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

#include "pal/block_relocation.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action dnas_menu_block_exit_ops[];
extern s32 crypto_normalize_id(u32);

/* Runs each word operation packed in the block mode over the range from `start` to
   `end`. Returns 0. */
s32 dnas_menu_block_exit(u32 start, u32 end, u32 base, u32 mode, s32 skip_count, const void *skip_offsets)
{
    s32 i;
    s32 operations = crypto_normalize_id(mode);
    s32 operation_count = (u32)operations >> 28;

    for (i = 0; i < operation_count; ++i) {
        dnas_menu_block_exit_ops[(operations >> (i * 4)) & 15](start, end, base, skip_count, skip_offsets);
    }
    return 0;
}
