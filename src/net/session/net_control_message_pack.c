/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);

/* Packs a short control message (a type byte of 1 to 3 or 7 to 10, a halfword, and for type 7 a
   second halfword) into arg0 and stores its length in *out_length. Returns 0, or 2 for a bad type or a
   buffer that is too small. */
s32 net_control_message_pack(u8 *out, u32 capacity, u32 *out_length, u8 type, u16 arg4, u32 arg5) {
    u8 buf[0x200];
    u8 *p = buf;
    u32 length;

    if ((u8)(type - 1) >= 3 && type != 7 && type != 8 && type != 10 && type != 9) {
        return 2;
    }
    *p++ = type;
    dme_write_le16(p, arg4);
    p += 2;
    length = 3;
    if (type == 7) {
        dme_write_le16(p, arg5 & 0xFFFF);
        length = 5;
    }
    if (capacity < length || out == NULL) {
        return 2;
    }
    libc_memcpy(out, buf, length);
    *out_length = length;
    return 0;
}
