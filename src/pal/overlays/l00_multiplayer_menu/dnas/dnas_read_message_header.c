/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    char _p8[0x1C];
    u32 f24;
} Type1;

extern s32 dnas_check_header_magic(Type1 *);
extern s32 dnas_check_reply_type(s32, s32, Type1 *);
extern s32 dnas_save_server_token(s32 *);
extern s32 dnas_check_server_token(Type1 *);
u32 func_L00_004F1710(u32 value);

/* Validates a reply's message header, sets a flag when the second check returns 0, and outputs
   the payload length. Returns 0x28, or -0x6A. */
s32 dnas_read_message_header(s32 kind, s32 arg1, u32 *out, Type1 *p, s32 *fresh)
{
    s32 r;

    if (dnas_check_header_magic(p) < 0) {
        return -0x6A;
    }
    r = dnas_check_reply_type(kind, arg1, p);
    if (r < 0) {
        return -0x6A;
    }
    if (r == 0) {
        *fresh = 1;
    }
    if (kind == 5) {
        dnas_save_server_token(&p->f4);
    } else if (dnas_check_server_token(p) < 0) {
        return -0x6A;
    }
    *out = func_L00_004F1710(p->f24);
    return 0x28;
}
