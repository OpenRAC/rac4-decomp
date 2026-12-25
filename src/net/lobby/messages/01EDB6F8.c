/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Stream;
typedef struct { Stream st; Stream save; u8 f28; char _p29[0x23]; } Ctx;
extern void *libc_memset(void *, s32, u32);
extern void func_01EAA0D0(Ctx *, u8 *, u8 *);
/* Sets up a write stream over a buffer, leaving room for the header. Returns 0 or -21. */
s32 func_01EDB6F8(Ctx *rpc, u32 size) {
    u32 n = size - sizeof(Ctx);
    u8 *p;
    if (rpc == 0) {
        return -0x15;
    }
    if (size < sizeof(Ctx)) {
        return -0x15;
    }
    libc_memset(rpc, 0, sizeof(Ctx));
    p = (u8 *)(rpc + 1);
    func_01EAA0D0(rpc, p, p + n);
    rpc->st.f8 += sizeof(Ctx);
    rpc->save = rpc->st;
    rpc->f28 = 1;
    return 0;
}
