/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B5748 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u8 pad0[0x10688];
    unsigned long flags;
    u8 pad1[0x4];
    s32 request;
    u8 pad2[0x20];
    s32 retry_flags;
    u8 pad3[0xC];
    s32 status_lock;
    u8 pad4[0x14];
    s32 command;
    u8 pad5[0x1C];
    s32 status[3];
} DnasAuthView;

extern DnasAuthView dnas_session;

/* Copy n bytes from the source to the destination. */
static __inline__ void bcopy(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k = 0;
    do {
        d[k] = s[k];
        if (++k >= n) {
            break;
        }
    } while (1);
}

/* Translate the response byte at src into a negative DNAS error at out.
 * Return one byte consumed. */
s32 dnas_read_error_code(u8 *src, s32 *out) {
    u8 code;

    DNAS_BEGIN(func_L00_004F1548, 0, func_L00_004F9150);
    bcopy(src, &code, 1);
    switch (code) {
    case 0:
        *out = -108;
        break;
    case 1:
        *out = -101;
        break;
    case 2:
        *out = -102;
        break;
    case 3:
        *out = -103;
        break;
    case 4:
        *out = -104;
        break;
    case 5:
        *out = -105;
        break;
    case 9:
        *out = -110;
        break;
    /* Only the first such reply requests a retry. */
    case 0x60:
        if (!(dnas_session.retry_flags & 1)) {
            *out = -109;
            dnas_session.retry_flags |= 1;
            break;
        }
        /* fall through */
    default:
        *out = -800 - code;
        break;
    }
    DNAS_END(func_L00_004F1548, 0, func_L00_004F9150);
    return 1;
}
