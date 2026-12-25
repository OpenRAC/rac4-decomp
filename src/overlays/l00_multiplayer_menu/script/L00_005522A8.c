/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void ber_node_table_init(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* clears the object, inits its sub-object, stores a value */
void func_L00_005522A8(void *arg0, s32 arg1) {
    libc_memset(arg0, 0, 0xE8);
    ber_node_table_init((u8 *)arg0 + 8, 0, 0, 0);
    *(s32 *)arg0 = arg1;
}
