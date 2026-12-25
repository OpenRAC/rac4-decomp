#include "common.h"
#include "names/game.h"

s32 func_004537D0(void *, s32, s32);
extern s32 D_242840_[];
#define D_242840 (D_242840_[0])

/* Copies the 0x3C0-byte scratchpad table at 0x70003A00 to memory. */
void moby_save_scratch_table(void) {
    func_004537D0(&D_242840, 0x70003A00, 0x3C0);
}
