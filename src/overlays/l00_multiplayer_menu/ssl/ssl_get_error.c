/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4998). */
/* OpenSSL SSL_get_error (ssl_lib.c) */
typedef struct {
    char _p0[0x104];
    s32 f104;
} Type2;
typedef struct {
    s32 version;
    char _p4[0x2C - 0x4];
    s32 shutdown;
    char _p30[0x54 - 0x30];
    Type2 *s3;
} Type3;

extern unsigned long err_peek_error(void);
extern s32 ssl_get_want_state(void *);
extern s32 ssl_get_rbio(void *);
extern s32 ssl_get_wbio(void *);
extern s32 bio_read_flag(void *);
extern s32 bio_write_flag(void *);
extern s32 bio_should_io_special(void *);
extern s32 bio_retry_reason(void *);

/* Turns an I/O return value into an SSL error code from the error queue, the wanted operation
   and the BIO retry flags. */
s32 SSL_get_error(Type3 *ssl, s32 ret) {
    s32 reason;
    unsigned long error;
    void *bio;

    if (ret > 0) {
        return 0;
    }
    error = err_peek_error();
    if (error != 0) {
        if ((s32)((error >> 24) & 0xFF) == 2) {
            return 5;
        } else {
            return 1;
        }
    }
    if (ret < 0 && ssl_get_want_state(ssl) == 3) {
        bio = (void *)ssl_get_rbio(ssl);
        if (bio_read_flag(bio)) {
            return 2;
        } else if (bio_write_flag(bio)) {
            return 3;
        } else if (bio_should_io_special(bio)) {
            reason = bio_retry_reason(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (ret < 0 && ssl_get_want_state(ssl) == 2) {
        bio = (void *)ssl_get_wbio(ssl);
        if (bio_write_flag(bio)) {
            return 3;
        } else if (bio_read_flag(bio)) {
            return 2;
        } else if (bio_should_io_special(bio)) {
            reason = bio_retry_reason(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (ret < 0 && ssl_get_want_state(ssl) == 4) {
        return 4;
    }
    if (ret == 0) {
        if (ssl->version == 2) {
            return 6;
        } else {
            if ((ssl->shutdown & 2) && ssl->s3->f104 == 0) {
                return 6;
            }
        }
    }
    return 5;
}
