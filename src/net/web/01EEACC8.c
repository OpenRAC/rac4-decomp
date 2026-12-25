/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern const char D_0019B870[];

/* Parses the status line held at 0x698 and then each header line that follows. Returns the word
   the header parser sets. */
s32 func_01EEACC8(u8 *connection) {
    struct {
        s32 sp0;
        void *sp4;
    } cursor;

    cursor.sp0 = 0;
    cursor.sp4 = connection + 0x698;
    cursor.sp4 = (void *)func_01EEB110(connection, cursor.sp4);
    if (cursor.sp4 == 0) {
        assert_fail(D_0019B870, 0x2B3);
        *(s32 *)(connection + 0x869C) = 0x258;
    } else {
        while (func_01EEB1B0(connection, &cursor.sp4, &cursor.sp0) != 0) {
        }
    }
    return cursor.sp0;
}
