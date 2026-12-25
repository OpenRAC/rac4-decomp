#include "common.h"
#include "names/game.h"

s32 func_004537D0(s32, void *, s32);
extern s32 D_242840_[];
#define D_242840 (D_242840_[0])

/* Copies the saved 0x3C0-byte table back to scratchpad at 0x70003A00. */
void moby_restore_scratch_table(void) {
    func_004537D0(0x70003A00, &D_242840, 0x3C0);
}
