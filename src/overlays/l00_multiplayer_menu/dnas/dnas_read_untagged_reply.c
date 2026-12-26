/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D9330 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct DnasReadPayloadReplyView {
    /* 0x00000 */ u8 pad0[0x1069A];
    /* 0x1069A */ u8 status;
} DnasReadPayloadReplyView;
typedef struct DnasReadPayloadReplyView2 {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 kind;
} DnasReadPayloadReplyView2;
s32 dnas_read_typed_reply_leading_byte(u8 *);
s32 dnas_read_payload_length(u8 *, DnasReadPayloadReplyView2 *);
s32 dnas_read_payload(u8 *, DnasReadPayloadReplyView2 *);

extern DnasReadPayloadReplyView dnas_session;

/* Read a typed payload from data into reply or translate its status
 * into error. Return length consumed or a negative status. */
s32 dnas_read_untagged_reply(u8 *data, s32 length, DnasReadPayloadReplyView2 *reply, s32 *error) {
    DnasReadPayloadReplyView *session;
    u8 *cursor = data + dnas_read_typed_reply_leading_byte(data);
    s32 n;
    s32 result;

    session = &dnas_session;
    if (session->status >= 2) {
        DNAS_BEGIN(func_L00_00515130, 0, func_L00_004F9150);
        switch (session->status) {
        case 2:
            *error = -0x2BD;
            break;
        case 3:
            *error = -0x2BE;
            break;
        case 4:
            *error = -0x2BF;
            break;
        }
        DNAS_END(func_L00_00515130, 0, func_L00_004F9150);
    } else {
        switch (session->status) {
        case 0:
            reply->kind = 1;
            break;
        case 1:
            reply->kind = 2;
            break;
        }
        result = dnas_read_payload_length(cursor, reply);
        if (result < 0) return result;
        cursor += result;
        cursor += dnas_read_payload(cursor, reply);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
