/* cflags: @ee296 -O2 -G0 -fno-thread-jumps */
#include "common.h"
#include "names/game.h"

extern void func_00126E20(s32);
extern void func_00404BE8(s32, s32 *, s32 *, s32 *);
extern void dnas_block_exit(s32, s32, s32, s32, s32, s32);
extern void dnas_run_word_chain_b(s32, s32, s32, s32, s32, s32);

/* Third driver of the encrypted code blocks: looks up the block's data, transforms the code in
   the direction the entry's parity selects and flushes the caches. */
void func_00404B10(s32 base, s32 key, s32 mode, u32 entry) {
    s32 origin;
    s32 count;
    s32 payload;
    s32 delta;
    s32 odd;
    s32 marker;
    s32 id;

    delta = key ^ mode;
    id = entry >> 1;
    odd = entry & 1;
    marker = base - 0x14;
    if (odd) {
        marker = (base - delta) - 0x14;
    }
    if (!odd) {
        *(s32 *)marker = marker;
        func_00404BE8(id, &origin, &count, &payload);
        dnas_run_word_chain_b(base, base + delta, base - origin, mode, count, payload);
    } else {
        *(s32 *)marker = 0;
        func_00404BE8(id, &origin, &count, &payload);
        dnas_block_exit(base - delta, base, (base - delta) - origin, mode, count, payload);
    }
    func_00126E20(0);
    func_00126E20(2);
}
