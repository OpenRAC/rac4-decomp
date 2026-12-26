/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(s32);
extern void BN_MONT_CTX_free(void *arg0);

// Release the three owned blocks of an object, then the object itself.
s32 modexp_engine_free(void *self) {
    BN_MONT_CTX_free(*(void **)((u8 *)self + 0x10));
    if (*(s32 *)((u8 *)self + 0x14) != 0) {
        func_004FAD28(*(s32 *)((u8 *)self + 0x14));
    }
    if (*(s32 *)((u8 *)self + 0x18) != 0) {
        func_004FAD28(*(s32 *)((u8 *)self + 0x18));
    }
    func_004FAD28((s32)self);
    return 0;
}
