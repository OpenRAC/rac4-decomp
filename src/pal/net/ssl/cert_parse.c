/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u32 identifier; u32 f4; u32 f8; u32 fC; u32 length; } Tag;
typedef struct { u8 hash[0x10]; char name[0x40]; } Names;
typedef struct {
    u8 f0[0x10];
    u32 version;
    s32 f14;
    u32 algorithm;
    u32 serial_length;
    u32 key_length;
    u32 exponent;
    u8 f28[8];
    TimeValue start;
    TimeValue end;
    u8 serial[0x14];
    u8 digest[0x14];
    Names subject;
    Names issuer;
    u8 key[0x100];
    u8 signature[0x100];
} Certificate;

extern char cert_source_file_path[];
extern char str_item_n_type_null_tag[];
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void *libc_memcpy(void *, const void *, u32);
extern void rt_md2(const void *, s32, void *);
extern void rt_md4(const void *, s32, void *);
extern void rt_md5(const void *, s32, void *);
extern void rt_sha1(const void *, s32, void *, s32);
extern s32 asn1_lookup_oid(const void *key, s32 length);
extern s32 asn1_read_tag(Tag *t, u8 *p);
extern u32 cert_parse_body(Certificate *cert, u8 *p, u32 size);

/* Reads a signed X.509 certificate: its body, the digest of the body and the signature. Returns
   the length, or 0 when it is wrong. */
/* Reads an encoded certificate: its body, whose digest is kept for the check, the signature
   method and the signature; returns the bytes read, or 0 if they are not length.
   The two do { } while (0) keep the statements after them apart when they are scheduled. */
s32 cert_parse(Certificate *cert, u8 *p, s32 length)
{
    Tag item;
    u8 unused[0x14]; /* never used, but the disc keeps room for it in the frame */
    u32 parsed;
    u32 n;
    u32 body;
    u32 size;
    u32 method;
    u32 algorithm;
    u8 *start;

    parsed = 0;
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier != 0x30) {
        return 0;
    }
    start = p;
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier != 0x30) {
        return 0;
    }
    size = n + item.length;
    body = cert_parse_body(cert, p, item.length);
    if (body != item.length) {
        return 0;
    }
    p += body;
    parsed += body;
    switch (cert->algorithm) {
    case 1:
        rt_md2(start, size, cert->digest + 4);
        break;
    case 2:
        rt_md4(start, size, cert->digest + 4);
        break;
    case 3:
        rt_md5(start, size, cert->digest + 4);
        break;
    case 4:
        rt_sha1(start, size, cert->digest, sizeof(cert->digest));
        break;
    default:
        return 0;
    }
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier != 0x30) {
        goto invalid;
    }
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier != 6) {
        goto invalid;
    }
    do {
        method = asn1_lookup_oid(p, item.length);
    } while (0);
    p += item.length;
    parsed += item.length;
    switch (method) {
    case 8:
        algorithm = 1;
        break;
    case 9:
        algorithm = 2;
        break;
    case 10:
        algorithm = 3;
        break;
    case 11:
        algorithm = 4;
        break;
    default:
        return 0;
    }
    if (algorithm != cert->algorithm) {
        cert->f14 &= ~0x10;
        cert->f14 |= 8;
    }
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier != 5) {
        libc_assert_fail(cert_source_file_path, 768, str_item_n_type_null_tag);
    }
    do {
        parsed += item.length;
    } while (0);
    p += item.length;
    n = asn1_read_tag(&item, p);
    p += n;
    parsed += n;
    if (item.identifier == 3) {
        libc_memcpy(cert->signature + sizeof(cert->signature) - item.length, p, item.length);
    } else {
    invalid:
        return 0;
    }
    parsed += item.length;
    return parsed == length ? parsed : 0;
}
