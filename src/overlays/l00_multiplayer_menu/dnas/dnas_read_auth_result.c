/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D9058 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


extern u8 dnas_session[];
extern s32 dnas_read_auth_result_leading_byte(u8 *);
extern s32 dnas_read_auth_result_second_byte(u8 *);
extern s32 dnas_get_device_mode(void);
extern s32 dnas_get_reply_tag_length(u8 *);
extern s32 dnas_reply_size(u8 *, u8 *);

/* Reads the authentication result reply, checks its length, stores the returned data and clears
   a mode flag. Returns the length, or a negative error. */
s32 dnas_read_auth_result(u8 *reply, s32 expected_length) {
    u8 *cursor;
    u8 *signature;
    s32 length;
    s32 r;
    u8 *base;
    s32 flags;

    cursor = reply;
    cursor += dnas_read_auth_result_leading_byte(reply);
    cursor += dnas_read_auth_result_second_byte(cursor);
    signature = cursor;
    cursor += 0x80;
    length = cursor - reply;
    if (expected_length != length) {
        return -0x6A;
    }
    base = dnas_session;
    if (*(s32 *)(base + 0x10738) >= 0) {
        r = dnas_get_device_mode();
        if (r < 0) {
            return r;
        }
        if (r != 0) {
            r = dnas_get_reply_tag_length(base + 0x10534);
            if (r < 0) {
                return r;
            }
        } else {
            cursor = base + 0x10534;
            r = dnas_reply_size(signature, cursor);
            if (r < 0) {
                return r;
            }
        }
    }
    {
        u8 *b2 = dnas_session;
        flags = *(s32 *)(b2 + 0x106B8);
        if (flags & 1) {
            *(s32 *)(b2 + 0x106B8) = flags & ~1;
        }
    }
    return length;
}
