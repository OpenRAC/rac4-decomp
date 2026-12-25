/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 func_0054AAD8(s32);
extern s32 D_0021DE10_[];
#define D_0021DE10 (D_0021DE10_[0])

/* Looks up the challenge set of the current level and discards the result. */
void func_0054A9D0(void) {
    func_0054AAD8(current_level);
}
