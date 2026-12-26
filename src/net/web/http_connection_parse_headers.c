/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern const char str_chttp_cpp[];

/* Parses the status line held at 0x698 and then each header line that follows. Returns the word
   the header parser sets. */
s32 http_connection_parse_headers(u8 *connection) {
    struct {
        s32 sp0;
        void *sp4;
    } cursor;

    cursor.sp0 = 0;
    cursor.sp4 = connection + 0x698;
    cursor.sp4 = (void *)http_parse_status_line(connection, cursor.sp4);
    if (cursor.sp4 == 0) {
        assert_fail(str_chttp_cpp, 0x2B3);
        *(s32 *)(connection + 0x869C) = 0x258;
    } else {
        while (http_parse_header_line(connection, &cursor.sp4, &cursor.sp0) != 0) {
        }
    }
    return cursor.sp0;
}
