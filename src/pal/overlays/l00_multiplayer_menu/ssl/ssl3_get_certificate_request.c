/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004C7CD0. */
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);
extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void ssl3_send_alert(void *, s32, s32);
extern void *func_L00_00508528__pal(s32);
extern s32 func_L00_005086E0(void *, void *);
extern void func_L00_00508810(void *, void (*)(void *));

/* OpenSSL ssl3_get_certificate_request (s3_clnt.c) */
typedef struct {
    u8 pad0[0x10];
    unsigned long algorithms;
} MenuCipherInfo;

typedef struct {
    u8 pad0[0x158];
    s32 message_type;
    MenuCipherInfo *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
    s32 cert_req;
    s32 ctype_num;
    u8 ctype[8];
    void *ca_names;
} MenuCertificateRequestState;

typedef struct {
    s32 length;
    u8 *data;
} MenuRequestBuffer;

typedef struct {
    s32 version;
    u8 pad4[0x38];
    MenuRequestBuffer *init_buf;
    u8 pad40[0x14];
    MenuCertificateRequestState *s3;
    u8 pad58[0x100 - 0x58];
    unsigned long options;
    u8 pad108[0x120 - 0x108];
    long max_cert_list;
} MenuCertificateRequestConnection;

extern s32 ssl3_ca_name_compare(void **, void **);
extern void *func_L00_004F81B8(void *, u8 **, long);
extern void ssl_dispatch_name_free(void *);
extern void func_L00_0051A3C8(void);

/* Reads an optional CertificateRequest, keeping the accepted certificate types and the list of
   CA names. Returns 1 on success, leaving the message for the next step if it is a
   ServerHelloDone. */
s32 func_L00_00503FD0(MenuCertificateRequestConnection *ssl) {
    s32 got_message;
    s32 result;
    unsigned long n, names_read, l;
    u32 names_len, ctype_num, i;
    void *name;
    u8 *cursor, *name_end;
    void *ca_names;

    result = 0;
    ca_names = 0;
    l = 0x19000;
    if (ssl->max_cert_list) {
        l = ssl->max_cert_list;
    }
    n = ssl3_get_message(ssl, 0x1150, 0x1151, -1, l, &got_message);
    if (!got_message) {
        return (s32)n;
    }

    ssl->s3->cert_req = 0;

    if (ssl->s3->message_type == 0xE) {
        ssl->s3->reuse_message = 1;
        return 1;
    }

    if (ssl->s3->message_type != 0xD) {
        ssl3_send_alert(ssl, 2, 10);
        func_L00_004F89C8(20, 135, 262, 0, 0);
        goto err;
    }

    if (ssl->version > 0x300) {
        l = ssl->s3->new_cipher->algorithms;
        if (l & 0x100) {
            ssl3_send_alert(ssl, 2, 10);
            func_L00_004F89C8(20, 135, 232, 0, 0);
            goto err;
        }
    }

    cursor = ssl->init_buf->data;

    if ((ca_names = func_L00_00508528__pal((s32)ssl3_ca_name_compare)) == 0) {
        func_L00_004F89C8(20, 135, 33, 0, 0);
        goto err;
    }

    ctype_num = *(cursor++);
    if (ctype_num > 7) {
        ctype_num = 7;
    }
    for (i = 0; i < ctype_num; i++) {
        ssl->s3->ctype[i] = cursor[i];
    }
    cursor += ctype_num;

    names_len = (cursor[0] << 8) | cursor[1];
    cursor += 2;

    if ((names_len + ctype_num + 2 + 1) != n) {
        ssl3_send_alert(ssl, 2, 50);
        func_L00_004F89C8(20, 135, 159, 0, 0);
        goto err;
    }

    for (names_read = 0; names_read < names_len;) {
        l = (((u32)cursor[0]) << 8) | ((u32)cursor[1]);
        cursor += 2;
        if ((l + names_read + 2) > names_len) {
            if (ssl->options & 0x20000000) {
                goto cont;
            }
            ssl3_send_alert(ssl, 2, 50);
            func_L00_004F89C8(20, 135, 132, 0, 0);
            goto err;
        }

        name_end = cursor;

        if ((name = func_L00_004F81B8(0, &name_end, l)) == 0) {
            if (ssl->options & 0x20000000) {
                goto cont;
            } else {
                ssl3_send_alert(ssl, 2, 50);
                func_L00_004F89C8(20, 135, 0x80D, 0, 0);
                goto err;
            }
        }

        if (name_end != (cursor + l)) {
            ssl3_send_alert(ssl, 2, 50);
            func_L00_004F89C8(20, 135, 131, 0, 0);
            goto err;
        }
        if (!func_L00_005086E0(ca_names, name)) {
            func_L00_004F89C8(20, 135, 33, 0, 0);
            goto err;
        }

        cursor += l;
        names_read += l + 2;
    }

    if (0) {
cont:
        func_L00_0051A3C8();
    }

    ssl->s3->cert_req = 1;
    ssl->s3->ctype_num = ctype_num;
    if (ssl->s3->ca_names != 0) {
        func_L00_00508810(ssl->s3->ca_names, ssl_dispatch_name_free);
    }
    ssl->s3->ca_names = ca_names;
    ca_names = 0;

    result = 1;
err:
    if (ca_names != 0) {
        func_L00_00508810(ca_names, ssl_dispatch_name_free);
    }
    return result;
}
