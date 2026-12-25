/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj {
    s32 unk0;
    u8 pad[0x30];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Obj;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern Obj *cert_list_add(Obj *o);
extern void *cert_create(s32 a0, s32 a1, s32 a2, s32 a3);
extern void cert_destroy(Obj *o);
extern s32 cert_parse(void *a0, void *a1, s32 a2);

extern s32 D_0016A934[];
extern s32 D_0016A938[];
extern char D_00199F28[];
extern char D_0019A2C8[];
extern char D_0019A2F0[];

/* Reads the server's certificate chain: parses each one, keeps the first as the server
   certificate and adds the others to the list. Returns the bytes read. */
s32 ssl_read_certificate(Obj *link, u8 *data, u32 size) {
    u32 consumed = 3;
    u8 *p = data;
    u32 v;
    v = *p++;
    v = (v << 8) + *p++;
    v = (v << 8) + *p++;
    if (v + consumed != size) {
        libc_assert_fail(D_00199F28, 0x440, D_0019A2C8);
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
        certificate = cert_create(0, D_0016A934[0], D_0016A938[0], link->unk3C);
        consumed += 3;
        r = cert_parse(certificate, p, len);
        p += len;
        if (r != len) {
            libc_assert_fail(D_00199F28, 0x451, D_0019A2F0);
        }
        consumed += len;
        if (link->unk34 == 0) {
            link->unk34 = (s32)certificate;
        } else if (cert_list_add(certificate) == 0) {
            cert_destroy(certificate);
        }
    }
    link->unk0 = 8;
    return consumed;
}
