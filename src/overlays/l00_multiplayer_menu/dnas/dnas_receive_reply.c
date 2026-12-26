/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D98F8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct DnasSession {
    /* 0x00000 */ u8 pad0[0x1069C];
    /* 0x1069C */ s32 header_buffer;
    /* 0x106A0 */ s32 header_length;
    /* 0x106A4 */ u8 *body_buffer;
    /* 0x106A8 */ s32 body_length;
    /* 0x106AC */ u8 pad1[0x106D0 - 0x106AC];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad2[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*receive)(u8 *, s32);
    /* 0x10720 */ s32 (*disconnect)(void);
} DnasSession;

extern DnasSession dnas_session;
extern s32 dnas_read_http_response_header(s32, s32 *);
extern s32 dnas_login_cancel_requested(void);
extern s32 dnas_random_menu(void);
extern void signal_sema(s32);
extern s32 poll_sema(s32);
extern s32 dnas_read_reply_body(s32, s32, s32, s32, s32 *);

static __inline__ void wipe_004D98F8(void *buf) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < 0x8033; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Reads the reply header, receives the body, parses it for the given state and disconnects.
   Returns the total bytes read, the parser's flag, or a negative error. */
s32 dnas_receive_reply(s32 reply_type, s32 arg1, s32 arg2) {
    s32 body_length;
    s32 flag;
    s32 status;
    s32 i;
    u8 *q;

    flag = 0;
    status = dnas_read_http_response_header(dnas_session.header_buffer, &body_length);
    if (status < 0) goto wipe;
    dnas_session.header_length = status;
    status = -0x259;
    if (dnas_login_cancel_requested() > 0) goto wipe;
    q = (u8 *)dnas_session.header_buffer;
    for (i = 0; i < 0x400; i++) {
        q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    signal_sema(dnas_session.sema);
    status = dnas_session.receive(dnas_session.body_buffer, body_length);
    poll_sema(dnas_session.sema);
    if (status < 0) goto wipe;
    if (status != body_length) {
        status = -0x6B;
        goto wipe;
    }
    dnas_session.body_length = status;
    status = dnas_read_reply_body(reply_type, status, arg1, arg2, &flag);
    if (status < 0) goto wipe;
    wipe_004D98F8(dnas_session.body_buffer);
    signal_sema(dnas_session.sema);
    status = dnas_session.disconnect();
    poll_sema(dnas_session.sema);
    if (status < 0) return status;
    if (dnas_login_cancel_requested() > 0) return -0x259;
    if (flag != 0) return flag;
    return dnas_session.header_length + dnas_session.body_length;
wipe:
    wipe_004D98F8(dnas_session.body_buffer);
    signal_sema(dnas_session.sema);
    dnas_session.disconnect();
    poll_sema(dnas_session.sema);
    return status;
}
