/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"
extern void func_004FAD28(void *);
extern void func_00538B40(s32);
extern void bn_free(void *);
/* Frees the DH method state: its four big numbers, the Montgomery context and the state itself. */
s32 dh_method_cleanup(void *ctx) {
    u8 *state = *(u8 **)((u8 *)ctx + 8);
    if (state == 0) return 0;
    bn_free(state + 0xC);
    bn_free(state + 0x20);
    bn_free(state + 0x34);
    bn_free(state + 0x48);
    if (*(s32 *)(state + 0x64) != 0) func_00538B40(*(s32 *)(state + 0x64));
    func_004FAD28(state);
    return 0;
}
