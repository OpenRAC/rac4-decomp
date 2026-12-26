/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p[0x15C]; char name[1]; } StatusDetails;
extern s32 libc_strlen(char *);
extern s32 libc_snprintf();
extern u8 libc_ctype_table[];
/* Message formatter: trims trailing whitespace from the field at details +0x15C and prints it
   through the format string. */
s32 net_status_format_extra(s32 buf, s32 size, s32 format, s32 status, StatusDetails *details) {
    char *text = details->name;
    s32 length = libc_strlen(text);
    while (length != 0 && (libc_ctype_table[(s32)text[length - 1]] & 8)) {
        text[--length] = 0;
    }
    return libc_snprintf(buf, size, format, text);
}
