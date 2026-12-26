/* cflags: @ee296 -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strstr(char *searchee, char *lookfor);
extern char str_svml_5[];
extern char str_xml_2[];

/* Returns whether either of two end markers appears in the last 1024 bytes of the received text. */
s32 http_reply_has_end_marker(char *connection, char *text, s32 length) {
    s32 window = 0x400;
    s32 start;
    char *p;

    start = (length > window) ? (length - window) : 0;
    p = text + start;
    if (libc_strstr(p, str_svml_5) != 0) {
        return 1;
    }
    return libc_strstr(p, str_xml_2) != 0;
}
