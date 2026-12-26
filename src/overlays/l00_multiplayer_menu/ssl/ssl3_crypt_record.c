/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct SslRecord {
    s32 f0;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} SslRecord;

typedef struct SslConnection {
    u8 pad0[0x54];
    u8 *s3;
    u8 pad58[0x70 - 0x58];
    s32 read_cipher_ctx;
    u8 pad74[0x7C - 0x74];
    s32 write_cipher_ctx;
    u8 pad80[0xB0 - 0x80];
    s32 session;
} SslConnection;

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 func_0051A708(s32);
extern void func_00540840(s32, u8 *, u8 *, s32);
extern s32 func_00540E70(s32);
extern void ERR_put_error(int, int, int, int, int);
extern void ssl3_send_alert(SslConnection *, s32, s32);

/* Encrypts or decrypts the record with the current cipher, adding or checking and removing block
   padding; without a cipher it only copies the data. Returns 0 on bad padding. */
s32 ssl3_crypt_record(SslConnection *ssl, s32 send) {
    SslRecord *record;
    s32 cipher_ctx;
    s32 ok;
    u64 length;
    s32 block_size;
    s32 pad;

    if (send != 0) {
        cipher_ctx = ssl->write_cipher_ctx;
        record = (SslRecord *)(ssl->s3 + 0xCC);
    } else {
        cipher_ctx = ssl->read_cipher_ctx;
        record = (SslRecord *)(ssl->s3 + 0xB4);
    }
    ok = 0;
    if (cipher_ctx != 0) {
        ok = func_00540E70(cipher_ctx);
    }
    if (ssl->session == 0 || cipher_ctx == 0 || ok == 0) {
        libc_memcpy(record->data, record->input, record->length);
        record->input = record->data;
    } else {
        length = record->length;
        block_size = func_0051A708(cipher_ctx);
        if (block_size != 1 && send != 0) {
            pad = block_size - (s32)length % block_size;
            length += pad;
            record->length += pad;
            record->input[length - 1] = pad - 1;
        }
        func_00540840(cipher_ctx, record->data, record->input, length);
        if (block_size != 1 && send == 0) {
            pad = record->data[length - 1] + 1;
            if (block_size < pad) {
                ERR_put_error(0x14, 0x86, 0x81, 0, 0);
                ssl3_send_alert(ssl, 2, 0x33);
                return 0;
            }
            record->length -= pad;
        }
    }
    return 1;
}
