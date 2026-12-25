/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D7B38 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct S_004D7B38 {
    u8 pad0[0x1069C];
    u8 *header_buffer; /* 1069C */
    s32 header_length; /* 106A0 */
    u8 *body_buffer;   /* 106A4 */
    s32 body_length;   /* 106A8 */
    u8 *send_buffer;   /* 106AC */
    s32 send_length;   /* 106B0 */
    u8 pad1[0x106D0 - 0x106B4];
    s32 sema;      /* 106D0 */
    u8 pad2[0x1070C - 0x106D4];
    s32 arg;       /* 1070C */
    u8 pad3[4];
    s32 (*connect)(void);        /* 10714 */
    s32 (*send)(u8 *, s32, s32); /* 10718 */
    u8 pad4[4];
    s32 (*disconnect)(void);   /* 10720 */
} S_004D7B38;

extern S_004D7B38 dnas_session;
s32 dnas_build_request(s32 op, s32 arg1, s32 arg2);
extern s32 func_L00_00511940(void);
extern s32 dnas_random_menu(void);
extern void func_00126BC0(s32);
extern s32 func_00126BF0(s32);

/* Builds a request, connects, sends header and body as one message and wipes the buffers.
   Returns the bytes sent, or a negative error, and disconnects on failure. */
s32 dnas_send_request(s32 op, s32 arg1, s32 arg2) {
    s32 status;
    s32 k;
    u8 *s;
    u8 *d;
    u8 *s2;
    u8 *d2;

    status = dnas_build_request(op, arg1, arg2);
    if (status < 0) {
        return status;
    }
    if (func_L00_00511940() > 0) {
        return -0x259;
    }
    func_00126BC0(dnas_session.sema);
    status = dnas_session.connect();
    func_00126BF0(dnas_session.sema);
    if (status >= 0) {
        d = dnas_session.send_buffer;
        s = dnas_session.header_buffer;
        for (k = 0; k < dnas_session.header_length; k++) {
            d[k] = s[k];
        }
        dnas_session.send_length = dnas_session.header_length;
        d2 = dnas_session.send_buffer + dnas_session.send_length;
        s2 = dnas_session.body_buffer;
        for (k = 0; k < dnas_session.body_length; k++) {
            d2[k] = s2[k];
        }
        dnas_session.send_length = dnas_session.send_length + dnas_session.body_length;
        {
            u8 *q = dnas_session.header_buffer;
            s32 n;
            for (n = 0; n < 0x400; n++) {
                q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
            }
        }
        {
            u8 *q = dnas_session.body_buffer;
            u32 n;
            for (n = 0; n < 0x8033; n++) {
                q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
            }
        }
        func_00126BC0(dnas_session.sema);
        status = dnas_session.send(dnas_session.send_buffer, dnas_session.send_length, dnas_session.arg);
        func_00126BF0(dnas_session.sema);
        if (status >= 0) {
            if (status != dnas_session.send_length) {
                status = -0x6B;
            } else {
                {
                    u8 *q = dnas_session.send_buffer;
                    u32 n;
                    for (n = 0; n < 0x8433; n++) {
                        q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
                    }
                }
                return status;
            }
        }
    }
    {
        u8 *q = dnas_session.header_buffer;
        s32 n;
        for (n = 0; n < 0x400; n++) {
            q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = dnas_session.body_buffer;
        u32 n;
        for (n = 0; n < 0x8033; n++) {
            q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = dnas_session.send_buffer;
        u32 n;
        for (n = 0; n < 0x8433; n++) {
            q[n] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    func_00126BC0(dnas_session.sema);
    dnas_session.disconnect();
    func_00126BF0(dnas_session.sema);
    return status;
}
