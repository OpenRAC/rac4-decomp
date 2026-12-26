/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9368). */
typedef struct Type2 Type2;
typedef struct Type3 {
    u8 pad0[0xA4];
    s32 write_left;
    s32 write_offset;
    s32 write_buffer;
    u8 padB0[0x38];
    s32 xE8;
    s32 xEC;
    s32 xF0;
    s32 xF4;
} Type3;
typedef struct Type4 {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x38];
    Type3 *s3;
} Type4;

struct Ssl;
struct Ssl3State;

typedef struct Type7 {
    s32 (*encrypt)(struct Ssl *, s32);
    s32 (*compute_mac)(struct Ssl *, u8 *, s32);
} Type7;

typedef struct Type8 {
    char _p0[0x54];
    Type7 *record_methods;
} Type8;

typedef struct Ssl {
    s32 version;
    s32 f4;
    Type8 *method;
    char _pC[0x54 - 0xC];
    struct Ssl3State *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} Ssl;

typedef struct Ssl3Buffer {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} Ssl3Buffer;

typedef struct Ssl3Record {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} Ssl3Record;

typedef struct Ssl3State {
    char _p0[0x9C];
    Ssl3Buffer wbuf;
    char _pB0[0xCC - 0xB0];
    Ssl3Record wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} Ssl3State;

struct Type4;
extern s32 ssl3_write_pending(struct Type4 *, s32, s32, s32);
extern s32 ssl3_dispatch_alert(void *);
extern void *libc_memcpy(void *, const void *, unsigned int);

/* Builds one SSL 3 record of the given type (header, copy, MAC, encryption) in the write buffer
   and sends it, after any pending output or alert. */
s32 ssl3_write_record(Type2 *ssl_ptr, s32 type, s32 data, s32 len) {
    Ssl *s = (Ssl *)ssl_ptr;
    u8 *buf = (u8 *)data;
    u8 *cursor;
    u8 *length_field;
    s32 i;
    s32 mac_size;
    s32 is_clear = 0;
    Ssl3Record *record;
    Ssl3Buffer *write_buffer;
    void *session;

    if (s->s3->wbuf.left != 0) {
        return ssl3_write_pending((struct Type4 *)s, type, (s32)buf, len);
    }
    if (s->s3->alert_dispatch) {
        i = ssl3_dispatch_alert(s);
        if (i <= 0) {
            return i;
        }
    }
    if (len == 0) {
        return len;
    }
    record = &s->s3->wrec;
    write_buffer = &s->s3->wbuf;
    session = s->session;
    if (session == 0 || s->enc_write_ctx == 0 || s->write_hash == 0) {
        is_clear = 1;
    }
    if (is_clear) {
        mac_size = 0;
    } else {
        mac_size = s->mac_size;
    }
    cursor = write_buffer->buf;
    *(cursor++) = type & 0xFF;
    record->type = type;
    *(cursor++) = s->version >> 8;
    *(cursor++) = s->version & 0xFF;
    length_field = cursor;
    cursor += 2;
    record->data = cursor;
    record->length = len;
    record->input = buf;
    libc_memcpy(record->data, record->input, record->length);
    record->input = record->data;
    if (mac_size != 0) {
        if (s->method->record_methods->compute_mac(s, &cursor[record->length], 1) <= 0) {
            goto err;
        }
        record->length += mac_size;
        record->input = cursor;
        record->data = cursor;
    }
    s->method->record_methods->encrypt(s, 1);
    length_field[0] = record->length >> 8;
    length_field[1] = record->length & 0xFF;
    record->type = type;
    record->length += 5;
    write_buffer->left = record->length;
    write_buffer->offset = 0;
    s->s3->wpend_tot = len;
    s->s3->wpend_buf = buf;
    s->s3->wpend_type = type;
    s->s3->wpend_ret = len;
    return ssl3_write_pending((struct Type4 *)s, type, (s32)buf, len);
err:
    return -1;
}
