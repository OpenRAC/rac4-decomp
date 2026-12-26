/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D7770 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct S_004D7740 { char pad[0x24]; u32 val; } S_004D7740;

typedef struct DnasSendState {
    /* 0x00000 */ u8 pad0[0x1069C];
    /* 0x1069C */ s32 header_buffer;
    /* 0x106A0 */ s32 header_length;
    /* 0x106A4 */ s32 body_buffer;
    /* 0x106A8 */ s32 body_length;
} DnasSendState;

extern DnasSendState dnas_session;
extern s32 dnas_write_message_header(s32, s32, s32);
extern s32 dnas_write_initial_request(s32);
extern s32 dnas_write_challenge_reply(s32);
extern s32 dnas_write_tagged_request(s32, s32);
extern s32 dnas_request_write_size_word(s32, s32);
extern s32 dnas_request_copy_block(s32, s32);
extern s32 dnas_build_http_headers(s32, s32, s32);
extern s32 dnas_random_menu(void);

static __inline__ void wipe_004D7770(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Builds the request for an operation (header plus payload) in the send buffers, records the
   payload length and returns the total length, or a negative error. */
s32 dnas_build_request(s32 op, s32 arg1, s32 arg2) {
    s32 header_length;
    s32 status;
    s32 total_length;
    s32 cursor;
    s32 result;
    DnasSendState *p;

    status = 0;
    cursor = dnas_session.body_buffer;
    total_length = 0;
    header_length = dnas_write_message_header(op, arg2, cursor);
    cursor += header_length;
    total_length += header_length;
    switch (op) {
    case 0:
        status = dnas_write_initial_request(cursor);
        if (status < 0) {
            result = status;
            goto wipe;
        }
        cursor += status;
        total_length += status;
        break;
    case 1:
        status = dnas_write_challenge_reply(cursor);
        if (status < 0) {
            result = status;
            goto wipe;
        }
        cursor += status;
        total_length += status;
        break;
    case 3:
        status = dnas_write_tagged_request(cursor, arg1);
        if (status < 0) {
            result = status;
            goto wipe;
        }
        cursor += status;
        total_length += status;
        break;
    case 8:
        status = dnas_request_write_size_word(cursor, arg1);
        if (status < 0) {
            result = status;
            goto wipe;
        }
        cursor += status;
        total_length += status;
        break;
    case 2:
        status = dnas_request_copy_block(cursor, arg1);
        if (status < 0) {
            result = status;
            goto wipe;
        }
        cursor += status;
        total_length += status;
        break;
    default:
        result = -0x6B;
        goto wipe;
    }
    p = &dnas_session;
    cursor = p->body_buffer;
    dnas_set_payload_length((S_004D7740 *)cursor, status);
    p->body_length = header_length + status;
    status = dnas_build_http_headers(op, total_length, p->header_buffer);
    if (status < 0) {
        result = status;
        goto wipe;
    }
    p->header_length = status;
    result = status + total_length;
wipe:
    wipe_004D7770(&header_length, sizeof(header_length));
    wipe_004D7770(&status, sizeof(status));
    wipe_004D7770(&total_length, sizeof(total_length));
    wipe_004D7770(&cursor, sizeof(cursor));
    return result;
}
