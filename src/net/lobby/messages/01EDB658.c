/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Stream;
typedef struct { Stream st; Stream save; u8 f28; char _p29[0x23]; } Ctx;
extern void *libc_memset(void *, s32, u32);
extern void func_01EAA0D0(Ctx *, u8 *, u8 *);
extern s32 func_01EDB5C0(s32, Ctx *, Ctx *);
/* Sets up a read stream over a received packet and parses its header. */
s32 func_01EDB658(Ctx *rpc, u8 *packet) {
    if (rpc == 0) {
        return -0x15;
    }
    if (packet == 0) {
        return -0x15;
    }
    libc_memset(rpc, 0, sizeof(Ctx));
    func_01EAA0D0(rpc, packet, packet + sizeof(Ctx));
    rpc->save = rpc->st;
    return func_01EDB5C0(2, rpc, rpc);
}
