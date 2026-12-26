/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strncmp(void *, void *, s32);
extern void libc_snprintf(s32, s32, s32, u8 *);
extern char str_abort[];
/* Message formatter: prints the text at details +0x10C through the format string, skipping its
   first six characters when it starts with a five-character prefix. */
void net_status_format_text(s32 buf, s32 size, s32 format, s32 status, u8 *details) {
    u8 *text = details + 0x10C;
    libc_snprintf(buf, size, format, libc_strncmp(text, str_abort, 5) == 0 ? details + 0x112 : text);
}
