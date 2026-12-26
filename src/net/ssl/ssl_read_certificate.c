/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SslLink {
    s32 handshake_state;
    u8 pad[0x30];
    s32 server_certificate;
    s32 unk38;
    s32 unix_time;
} SslLink;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern SslLink *cert_list_add(SslLink *o);
extern void *cert_create(s32 a0, s32 a1, s32 a2, s32 a3);
extern void cert_destroy(SslLink *o);
extern s32 cert_parse(void *a0, void *a1, s32 a2);

extern s32 ssl_allocate_callback[];
extern s32 ssl_free_callback[];
extern char str_ssllib_c[];
extern char str_n_parsed_n_total_size_n[];
extern char str_n_cert_parsed_n_current_size[];

/* Reads the server's certificate chain: parses each one, keeps the first as the server
   certificate and adds the others to the list. Returns the bytes read. */
s32 ssl_read_certificate(SslLink *link, u8 *data, u32 size) {
    u32 consumed = 3;
    u8 *p = data;
    u32 v;
    v = *p++;
    v = (v << 8) + *p++;
    v = (v << 8) + *p++;
    if (v + consumed != size) {
        libc_assert_fail(str_ssllib_c, 0x440, str_n_parsed_n_total_size_n);
    }
    while (consumed < size) {
        u32 len;
        void *certificate;
        s32 r;
        len = *p++;
        len <<= 8;
        len += *p++;
        len <<= 8;
        len += *p++;
        certificate = cert_create(0, ssl_allocate_callback[0], ssl_free_callback[0], link->unix_time);
        consumed += 3;
        r = cert_parse(certificate, p, len);
        p += len;
        if (r != len) {
            libc_assert_fail(str_ssllib_c, 0x451, str_n_cert_parsed_n_current_size);
        }
        consumed += len;
        if (link->server_certificate == 0) {
            link->server_certificate = (s32)certificate;
        } else if (cert_list_add(certificate) == 0) {
            cert_destroy(certificate);
        }
    }
    link->handshake_state = 8;
    return consumed;
}
