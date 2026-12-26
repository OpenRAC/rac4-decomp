/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D9168 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasReadTaggedReplyView {
    /* 0x00000 */ u8 pad0[0x10699];
    /* 0x10699 */ u8 status;
} DnasReadTaggedReplyView;
s32 dnas_read_tagged_reply_leading_byte(u8 *);
s32 dnas_read_record_tag(u8 *, s32);
s32 dnas_read_tagged_length(u8 *, s32);
s32 dnas_read_tagged_payload(u8 *, s32);

extern DnasReadTaggedReplyView dnas_session;

/* Read status, tag and payload from data into reply, or set error.
 * Return length consumed or a negative status. */
s32 dnas_read_tagged_reply(u8 *data, s32 length, s32 reply, s32 *error) {
    DnasReadTaggedReplyView *session;
    u8 *cursor = data + dnas_read_tagged_reply_leading_byte(data);
    s32 n;
    s32 result;

    session = &dnas_session;
    if (session->status) {
        DNAS_BEGIN(func_L00_00514F68, 0, func_L00_004F9150);
        switch (session->status) {
        case 1:
            *error = -0xC9;
            break;
        case 2:
            *error = -0xCA;
            break;
        case 3:
            *error = -0xCB;
            break;
        case 4:
            *error = -0xCC;
            break;
        }
        DNAS_END(func_L00_00514F68, 0, func_L00_004F9150);
    } else {
        cursor += dnas_read_record_tag(cursor, reply);
        result = dnas_read_tagged_length(cursor, reply);
        if (result < 0) return result;
        cursor += result;
        cursor += dnas_read_tagged_payload(cursor, reply);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
