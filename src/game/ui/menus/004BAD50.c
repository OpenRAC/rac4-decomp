/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 func_00448350(s32);
s32 func_00458670();
s32 func_004E7830(s32);
extern s32 D_0021DE6C_[];
#define D_0021DE6C (D_0021DE6C_[0])

/* Stores the display mode, calls func_004E7830(1) and reapplies the display setup. */
void func_004BAD50(s32 mode) {
    progressive_scan = mode;
    func_004E7830(1);
    func_00458670();
    func_00448350(0);
}
