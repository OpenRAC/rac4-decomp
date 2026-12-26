/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9678). */
typedef struct Type2 Type2;

typedef struct Ssl3Record {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} Ssl3Record;

typedef struct Ssl3State {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 f94;
    u8 pad98[0xB4 - 0x98];
    Ssl3Record rrec;
    u8 padC4[0x100 - 0xC4];
    s32 f100;
    s32 f104;
    s32 f108;
    u8 pad10C[0x114 - 0x10C];
    s32 f114;
    s32 f118;
    u8 pad11C[0x120 - 0x11C];
    s32 f120;
} Ssl3State;

typedef struct SslSession {
    u8 pad0[0xAC];
    s32 fAC;
} SslSession;

typedef struct Ssl Ssl;
typedef void (*Cb3_004C9678)(Ssl *, s32, s32);
typedef void (*Cb4_004C9678)(Ssl *, s32, s32, s32);

typedef struct SslContext {
    u8 pad0[0x7C];
    Cb3_004C9678 f7C;
    Cb4_004C9678 f80;
    s32 f84;
    Cb3_004C9678 f88;
    s32 f8C;
} SslContext;

struct Ssl {
    s32 f0;
    u8 pad4[0x18 - 4];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Ssl *);
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[0x54 - 0x3C];
    Ssl3State *f54;
    u8 pad58[0x70 - 0x58];
    s32 f70;
    u8 pad74[0xB0 - 0x74];
    SslSession *fB0;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 fC0;
    Cb4_004C9678 fC4;
    s32 fC8;
    Cb3_004C9678 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    SslContext *fDC;
};

extern s32 ssl3_setup_buffers(void *);
extern s32 ssl3_get_record(void *);
extern void ssl3_request_renegotiation(void *);
extern s32 ssl3_check_renegotiation(void *);
extern s32 ssl3_finish_mac(void *);
extern void ssl_ctx_remove_session(void *, void *);
extern void *ssl_get_rbio(void *);
extern void bio_reset_retry_flags(void *);
extern void bio_mark_read_retry(void *);
extern void err_add_error_data(s32, ...);
extern s32 libc_sprintf(u8 *, u8 *, ...);
extern void *libc_memcpy(void *, const void *, unsigned int);
extern u8 D_004ACBC0[];
extern u8 str_ssl_alert_number[];
extern s32 ssl3_send_alert(void *, s32, s32);

/* Returns up to len bytes of the requested record type from the connection, handling alerts,
   renegotiation requests and change-cipher-spec records on the way. Returns 0 on shutdown and -1
   on error. */
s32 ssl3_read_bytes(Ssl *ssl, s32 type, s32 buf, s32 len)
{
    Ssl3Record *record;
    u8 tmp[16];
    Cb3_004C9678 handshake_info_callback = 0;
    Cb3_004C9678 callback = 0;
    Cb4_004C9678 alert_callback = 0;
    s32 alert_callback_arg = 0;
    s32 callback_arg = 0;
    s32 alert;
    s32 i;
    s32 j;
    s32 result;
    u32 n;

    if (ssl->f54->f94 == 0) {
        if (ssl3_setup_buffers(ssl) == 0) {
            return -1;
        }
    }
    if (ssl->f1C == 0 && (SSL_state((Type2 *)ssl) & 0x3000)) {
        if (ssl->f20 == 0) {
            ERR_put_error(0x14, 0x95, 0x44D, 0, 0);
            goto err;
        }
        i = ssl->f20(ssl);
        if (i < 0) {
            return i;
        }
        if (i == 0) {
            ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
            goto err;
        }
    }
start:
    ssl->f18 = 1;
    record = &ssl->f54->rrec;
    if (record->length == 0 || ssl->f38 == 0xF1) {
        result = ssl3_get_record(ssl);
        if (result <= 0) {
            return result;
        }
    }
    if ((ssl->f54->f100 != 0 && record->type != 0x16) ||
        ((ssl->f54->flags & 0x800000) && record->type != 0x14)) {
        ERR_put_error(0x14, 0x95, 0x91, 0, 0);
        goto err;
    }
    if (ssl->f2C & 2) {
        record->length = 0;
        ssl->f18 = 1;
        return 0;
    }
    if (record->type == 0x16 && record->length == 4 && record->data[0] == 0 && ssl->fB0 != 0 && ssl->fB0->fAC != 0) {
        if (record->data[1] != 0 || record->data[2] != 0 || record->data[3] != 0) {
            ERR_put_error(0x14, 0x95, 0x69, 0, 0);
            goto err;
        }
        if (ssl->fC0 != 0) {
            handshake_info_callback = ssl->fC0;
        } else if (ssl->fDC->f7C != 0) {
            handshake_info_callback = ssl->fDC->f7C;
        }
        if (handshake_info_callback != 0) {
            s32 save = ssl->f30;
            ssl->f30 = 0x1101;
            handshake_info_callback(ssl, 0x1001, 1);
            ssl->f30 = save;
        }
        if (SSL_state((Type2 *)ssl) == 3 && !(ssl->f54->flags & 1) && ssl->f54->f114 == 0) {
            ssl3_request_renegotiation(ssl);
            if (ssl3_check_renegotiation(ssl) != 0) {
                j = ssl->f20(ssl);
                if (j < 0) {
                    return j;
                }
                if (j == 0) {
                    ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
                    goto err;
                }
            }
        }
        record->length = 0;
        goto start;
    }
    if (record->type != type || (ssl->f2C & 1)) {
        if (record->type == 0x15) {
            alert = 0x32;
            if (record->length != 2 || record->off != 0) {
                ERR_put_error(0x14, 0x95, 0x65, 0, 0);
                goto f_err;
            }
            i = record->data[0];
            j = record->data[1];
            record->length = 0;
            if (ssl->fC0 != 0) {
                callback = ssl->fC0;
            } else if (ssl->fDC->f7C != 0) {
                callback = ssl->fDC->f7C;
            }
            if (ssl->fC4 != 0) {
                alert_callback = ssl->fC4;
                alert_callback_arg = ssl->fC8;
            } else if (ssl->fDC->f80 != 0) {
                alert_callback_arg = ssl->fDC->f84;
                alert_callback = ssl->fDC->f80;
            }
            if (callback != 0) {
                callback(ssl, 0x4004, (i << 8) | j);
            }
            if (alert_callback != 0) {
                alert_callback(ssl, 0x4004, (i << 8) | j, alert_callback_arg);
            }
            if (i == 1) {
                ssl->f54->f104 = j;
                if (j == 0) {
                    ssl->f2C |= 2;
                    return 0;
                }
                record->length = 0;
                goto start;
            }
            if (i == 2) {
                ssl->f18 = 1;
                ssl->f54->f108 = j;
                ERR_put_error(0x14, 0x95, j + 0x3E8, 0, 0);
                libc_sprintf(tmp, D_004ACBC0, j);
                err_add_error_data(2, str_ssl_alert_number, tmp);
                ssl->f2C |= 2;
                ssl_ctx_remove_session(ssl->fDC, ssl->fB0);
                return 0;
            }
            alert = 0x2F;
            ERR_put_error(0x14, 0x95, 0xF6, 0, 0);
            goto f_err;
        }
        if (ssl->f2C & 1) {
            ssl->f18 = 1;
            record->length = 0;
            return 0;
        }
        if (record->type == 0x14) {
            if (record->length != 1 || record->off != 0 || record->data[0] != 1) {
                ERR_put_error(0x14, 0x95, 0x67, 0, 0);
                goto err;
            }
            record->length = 0;
            ssl->f54->f100 = 1;
            if (ssl3_finish_mac(ssl) == 0) {
                goto err;
            }
            goto start;
        }
        if (record->type == 0x16 && ssl->f1C == 0) {
            if ((ssl->f30 & 0xFFF) == 3 && !(ssl->f54->flags & 1)) {
                if (ssl->f54->flags & 0x10) {
                    ssl->f30 = 0x11D0;
                    ssl->f54->flags &= ~0x10;
                } else {
                    ssl->f30 = 0x2000;
                    ssl->f28 = 1;
                }
            }
            j = ssl->f20(ssl);
            if (j < 0) {
                return j;
            }
            if (j == 0) {
                ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
                return -1;
            }
            ssl->f18 = 3;
            {
                void *bio = ssl_get_rbio(ssl);
                bio_reset_retry_flags(bio);
                bio_mark_read_retry(bio);
            }
            return -1;
        }
        switch (record->type) {
        default:
            if (ssl->f0 == 0x301) {
                goto start;
            }
        case 0x14:
        case 0x15:
        case 0x16:
            alert = 0xA;
            ERR_put_error(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        case 0x17:
            if (ssl->f54->f120 != 0 && ssl->f54->f118 != 0 &&
                (((ssl->f30 & 0x1000) && ssl->f30 >= 0x1110 && ssl->f30 < 0x1121) ||
                 ((ssl->f30 & 0x2000) && ssl->f30 < 0x2121 && ssl->f30 >= 0x2110))) {
                ssl->f54->f120 = 0;
                return -1;
            }
            alert = 0xA;
            ERR_put_error(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        }
    } else {
        if ((SSL_state((Type2 *)ssl) & 0x3000) && type == 0x17 && ssl->f70 == 0) {
            alert = 0xA;
            ERR_put_error(0x14, 0x95, 0x64, 0, 0);
            goto f_err;
        }
        if (ssl->f1C == 0) {
            if (ssl->fCC != 0) {
                callback = ssl->fCC;
                callback_arg = ssl->fD0;
            } else if (ssl->fDC->f88 != 0) {
                callback_arg = ssl->fDC->f8C;
                callback = ssl->fDC->f88;
            }
            if (callback != 0) {
                callback(ssl, 4, callback_arg);
            }
        }
        if (len <= 0) {
            return len;
        }
        n = len;
        if (record->length < n) {
            n = record->length;
        }
        libc_memcpy((void *)buf, record->data + record->off, n);
        record->length -= n;
        record->off += n;
        if (record->length == 0) {
            ssl->f38 = 0xF0;
            record->off = 0;
        }
        if (type == 0x16) {
            ssl3_update_finished_digests((Type2 *)ssl, buf, n);
        }
        return n;
    }
f_err:
    ssl3_send_alert(ssl, 2, alert);
err:
    return -1;
}
