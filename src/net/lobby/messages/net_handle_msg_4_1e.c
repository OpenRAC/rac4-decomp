/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Stream;
extern u8 D_0016A080[];
extern void *libc_memset(void *, s32, u32);
extern void func_01EAA0D0(Stream *, u8 *, u8 *);
extern s32 func_01EAA130(s32, Stream *, void *, s32);
extern s32 func_01EAA3B8(s32, Stream *, void *);
/* Handler for message 0x1E of class 4: clears the text buffer and reads two strings from the
   message into it (a 21-byte id and the text after it). Returns the bytes read, or -1 on a read
   error. */
s32 net_handle_msg_4_1e(s32 a, s32 b, s32 c, u8 *message) {
    Stream stream;
    libc_memset(D_0016A080, 0, 0x95);
    func_01EAA0D0(&stream, message, message + 0x200);
    func_01EAA130(2, &stream, D_0016A080, 0x15);
    func_01EAA3B8(2, &stream, D_0016A080 + 0x15);
    if (stream.f10 != 0) {
        return -1;
    }
    return stream.f8 - stream.f0;
}
