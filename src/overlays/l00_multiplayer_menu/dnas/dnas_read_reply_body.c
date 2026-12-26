/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D9650 (src/levels/39_multiplayer_menu/L39_004D9650.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasParseReplyView {
    /* 0x00000 */ u8 pad0[0x106A4];
    /* 0x106A4 */ s32 buf;
    /* 0x106A8 */ u8 pad106A8[0x10738 - 0x106A8];
    /* 0x10738 */ s32 err;
} DnasParseReplyView;

extern DnasParseReplyView dnas_session;
extern s32 dnas_read_message_header(s32, s32, s32 *, s32, s32 *);
extern s32 dnas_read_challenge(u8 *, s32);
extern s32 dnas_read_auth_result(s32, s32);
extern s32 dnas_read_tagged_reply(s32, s32, s32, s32);
extern s32 dnas_read_untagged_reply(s32, s32, s32, s32);
extern s32 dnas_read_acknowledgement(s32, s32, s32, s32);
extern s32 dnas_read_error_reply(s32, s32, s32);

/* Check type, flag and len, then dispatch the body to the reply or error
 * parser. Return bytes consumed or a negative status. */
s32 dnas_read_reply_body(s32 type, s32 len, s32 reply, s32 flag, s32 error) {
    s32 cursor = dnas_session.buf;
    s32 size = 0;
    s32 is_error = 0;
    s32 n;
    s32 result;

    n = dnas_read_message_header(type, flag, &size, cursor, &is_error);
    if (n < 0) {
        return n;
    }
    len -= n;
    cursor += n;
    if (len != size) {
        return -0x6A;
    }
    /* Type 4 carries a server error instead of the requested reply. */
    if (is_error > 0) {
        DNAS_BEGIN(func_L00_00515450, 0, func_L00_004F9150);
        switch (dnas_session.err) {
        case -0x191:
            return -0x191;
        case -0x193:
            return -0x193;
        case -0x192:
            return -0x192;
        case -0x6B:
            return -0x6B;
        case -0x6A:
            return -0x6A;
        }
        DNAS_END(func_L00_00515450, 0, func_L00_004F9150);
        result = dnas_read_error_reply(cursor, len, error);
        if (result < 0) {
            return result;
        }
        cursor += result;
    } else {
        switch (type) {
        case 5:
            result = dnas_read_challenge((u8 *)cursor, len);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 6:
            result = dnas_read_auth_result(cursor, len);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 7:
            result = dnas_read_tagged_reply(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 13:
            result = dnas_read_untagged_reply(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 12:
            result = dnas_read_acknowledgement(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        default:
            return -0x6A;
        }
    }
    return cursor - dnas_session.buf;
}
