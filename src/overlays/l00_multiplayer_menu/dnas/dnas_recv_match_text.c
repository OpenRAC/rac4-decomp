/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8168 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasMatchHttpTextView {
    /* 0x00000 */ u8 pad0[0x106D0];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad1[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*recv)(char *, s32);
} DnasMatchHttpTextView;

extern s32 dnas_random_menu(void);
extern void signal_sema(s32);
extern s32 poll_sema(s32);
extern DnasMatchHttpTextView dnas_session;

/* overwrites a local with random bytes before returning (as wipe does) */
/* wipe: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Read into buf while matching text, optionally reusing the first byte.
 * Update count and return the matched length or a negative status. */
s32 dnas_recv_match_text(u8 *buf, char *text, s32 have_first, s32 *count) {
    s32 ret = 0;
    char *cursor;
    s32 received;
    s32 len;

    DNAS_BEGIN(func_L00_00513F68, 0, func_L00_004F9150);
    cursor = (char *)buf;
    len = 1;
    if (have_first) {
        if (*cursor != *text) {
            ret = cursor - (char *)buf;
            goto out;
        }
        text += len;
        cursor += len;
    }
    do {
        if (*count + 1 > 0x400) {
            ret = -0x6A;
            goto out;
        }
        signal_sema(dnas_session.sema);
        received = dnas_session.recv(cursor, len);
        poll_sema(dnas_session.sema);
        ret = received;
        if (received < 0) goto out;
        if (received != len) {
            ret = -0x6B;
            goto out;
        }
        *count += received;
        if (*cursor != *text) {
            ret = cursor - (char *)buf;
            goto out;
        }
        text += received;
        cursor += received;
    } while (*text != 0);
    ret = cursor - (char *)buf;
out:
    wipe(&cursor, sizeof(cursor));
    DNAS_END(func_L00_00513F68, 0, func_L00_004F9150);
    return ret;
}
