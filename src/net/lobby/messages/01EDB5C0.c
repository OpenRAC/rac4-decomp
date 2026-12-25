/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EAA130(s32, s32, void *, s32);
extern s32 func_01EAA218(s32, s32, void *);
s32 func_01EDB478(s32 arg0, u8 *arg1, u8 *arg2);
/* Serializes the length, the byte at +0x28 and the rest of the RPC header. Returns 0, -10 or
   -21. */
s32 func_01EDB5C0(s32 mode, u8 *stream, u8 *header) {
    if (stream == 0) {
        return -0x15;
    }
    if (header == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, (s32)stream, header + 0x2C, 4) == 0) {
        return -0xA;
    }
    if (func_01EAA218(mode, (s32)stream, header + 0x28) == 0) {
        return -0xA;
    }
    return func_01EDB478(mode, stream, header);
}
