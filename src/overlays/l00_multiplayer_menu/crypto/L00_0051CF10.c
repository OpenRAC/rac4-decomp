/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern u8 D_004AE1F8[];

/* Add a reference to key under the key reference lock. */
void func_L00_0051CF10(s32 *key) {
    func_L00_004FAAF0(key + 2, 1, 10, D_004AE1F8, 0xAE);
}
