/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D83E0 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasReadHttpFieldView {
    /* 0x00000 */ u8 pad0[0x106D0];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad1[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*recv)(s8 *, s32);
} DnasReadHttpFieldView;

extern s32 dnas_random_menu(void);
extern void signal_sema(s32);
extern s32 poll_sema(s32);
extern DnasReadHttpFieldView dnas_session;

/* overwrites a local with random bytes before returning (as wipe does) */
/* wipe: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Read into buf through a delimiter in delim, updating the header byte
 * count. Return the cursor or an error. */
u8 *dnas_recv_skip_delimiters(u8 *buf, void *delim, s32 *count) {
    s32 ret;
    s8 *cursor;
    s32 received;
    s32 i;

    DNAS_BEGIN(func_L00_005141E0, 0, func_L00_004F9150);
    cursor = (s8 *)buf;
    for (;;) {
        if (*count + 1 > 0x400) {
            ret = -0x6A;
            goto out;
        }
        signal_sema(dnas_session.sema);
        received = dnas_session.recv(cursor, 1);
        poll_sema(dnas_session.sema);
        ret = received;
        if (received < 0) goto out;
        (*count)++;
        for (i = 0; ((s8 *)delim)[i] != 0 && *cursor != ((s8 *)delim)[i]; i++) {
        }
        if (((s8 *)delim)[i] == 0) {
            ret = (s32)cursor;
            goto out;
        }
        cursor++;
    }
out:
    wipe(&cursor, sizeof(cursor));
    DNAS_END(func_L00_005141E0, 0, func_L00_004F9150);
    return (u8 *)ret;
}
