/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    char _p8[0x1C];
    u32 f24;
} Type1;

extern s32 func_L00_00514EC0(Type1 *);
extern s32 func_L00_00514FB0(s32, s32, Type1 *);
extern s32 func_L00_004F0820(s32 *);
extern s32 func_L00_00515110(Type1 *);
u32 func_L00_004F1710(u32 value);

/* Validates a reply's message header, sets a flag when the second check returns 0, and outputs
   the payload length. Returns 0x28, or -0x6A. */
s32 dnas_read_message_header(s32 kind, s32 arg1, u32 *out, Type1 *p, s32 *fresh)
{
    s32 r;

    if (func_L00_00514EC0(p) < 0) {
        return -0x6A;
    }
    r = func_L00_00514FB0(kind, arg1, p);
    if (r < 0) {
        return -0x6A;
    }
    if (r == 0) {
        *fresh = 1;
    }
    if (kind == 5) {
        func_L00_004F0820(&p->f4);
    } else if (func_L00_00515110(p) < 0) {
        return -0x6A;
    }
    *out = func_L00_004F1710(p->f24);
    return 0x28;
}
