/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x54];
    s32 unk54;
    u8 pad58[8];
} Sha1Context;

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} Md5;

typedef struct {
    u8 pad0[0x3C];
    union {
        u32 word;
        u16 half[2];
        u8 byte[4];
    } unix_time;
    u8 pad40[8];
    u32 (*random_callback)(void);
    u32 session_id_length;
    u8 bytes[0x100];
    Sha1Context handshake_sha1;
    Md5 handshake_md5;
} SslLink;

extern u8 ssl_client_hello_cipher_suite[];
extern void rt_md5_init(s32 *);
extern void rt_sha1_init(Sha1Context *);
extern void rt_md5_update(Md5 *, u8 *, u32);
extern void rt_sha1_update(u8 *, u8 *, u32);
extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);

/* Writes the client hello that opens a secure connection: an SSL 2 compatible hello for a new
   session, or an SSL 3.0 hello naming the saved session id. Feeds it into both handshake digests
   and returns its length. */
s32 ssl_write_client_hello(SslLink *state, u8 *out)
{
    Md5 *md5 = &state->handshake_md5;
    Sha1Context *sha1 = &state->handshake_sha1;
    u8 *f70 = state->bytes + 0x20;
    u8 *cursor = state->bytes + 0x40;
    u8 *payload;
    u32 length;
    s32 written;

    rt_md5_init((s32 *)md5->state);
    rt_sha1_init(sha1);
    libc_memset(f70, 0, 0x20);
    libc_memset(cursor, 0, 0x20);

    if (state->session_id_length == 0) {
        s32 i;

        out[0] = (u8)-128;
        out[1] = 0;
        payload = out + 2;
        payload[0] = 1;
        out[3] = 3;
        cursor = out + 0xE;
        out[6] = 3;
        out[0xA] = 16;
        out[4] = 0;
        out[5] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[0xB] = ssl_client_hello_cipher_suite[0];
        out[0xC] = ssl_client_hello_cipher_suite[1];
        out[0xD] = ssl_client_hello_cipher_suite[2];
        i = 16;
        do {
            u32 v = state->random_callback();
            u32 part;
            cursor[--i] = v;
            part = v >> 8;
            cursor[--i] = part;
            part = v >> 16;
            cursor[--i] = part;
            part = v >> 24;
            cursor[--i] = part;
        } while (i != 0);

        __builtin_memcpy(state->bytes + 0x30, cursor, 0x10);
        cursor += 0x10;
        length = cursor - payload;
        written = cursor - out;
        out[1] = length;
    } else {
        u8 *dst = f70 + 4;
        u32 high;

        f70[0] = state->unix_time.byte[3];
        high = state->unix_time.half[1];
        state->bytes[0x21] = high;
        state->bytes[0x22] = state->unix_time.word >> 8;
        state->bytes[0x23] = state->unix_time.byte[0];
        while (dst < cursor) {
            u32 v = state->random_callback();
            u32 part;
            *dst++ = v;
            part = v >> 8;
            *dst++ = part;
            part = v >> 16;
            *dst++ = part;
            part = v >> 24;
            *dst++ = part;
        }

        out[1] = 3;
        out[0] = 0x16;
        payload = out + 5;
        cursor = out + 0x2C;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        payload[0] = 1;
        out[9] = 3;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[0xA] = 0;
        __builtin_memcpy(out + 0xB, f70, 0x20);
        out[0x2B] = state->session_id_length;
        libc_memcpy(cursor, (u8 *)state + (0x70 - state->session_id_length), state->session_id_length);
        cursor += state->session_id_length;

        *cursor++ = 0;
        *cursor++ = 2;
        *cursor++ = ssl_client_hello_cipher_suite[1];
        *cursor++ = ssl_client_hello_cipher_suite[2];
        *cursor++ = 1;
        *cursor++ = 0;
        length = cursor - payload;
        written = cursor - out;
        out[4] = length;
        out[3] = length >> 8;
        length -= 4;
        out[8] = length;
        out[7] = length >> 8;
        length += 4;
    }

    rt_md5_update(md5, payload, length);
    rt_sha1_update((u8 *)sha1, payload, length);
    return written;
}
