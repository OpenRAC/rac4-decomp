/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 identifier;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 length;
} Tag;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u32 signature_algorithm;
    u8 pad1C[0x38];
    u32 digest;
    u8 md_digest[0x1B0];
    u8 signature[0x100];
} Certificate;

extern char cert_source_file_path[];
extern char str_item_n_type_null_tag[];
extern s32 asn1_read_tag(Tag *, u8 *);
extern s32 cert_parse_body(Certificate *, u8 *, s32);
extern void rt_md2(const void *, s32, void *);
extern void rt_md4(const void *, s32, void *);
extern void rt_md5(const void *, s32, void *);
extern void rt_sha1(const void *, s32, void *, s32);
extern s32 asn1_lookup_oid(const void *, s32);
extern void libc_assert_fail(char *, s32, char *);
extern void *libc_memcpy(void *, const void *, u32);

/* Reads a signed certificate: its body, whose digest is made with the method that the body names, then the name of the
 * signature's method and the signature, which goes to the end of its field. Returns the length, or 0 when it is wrong. */
s32 cert_parse(Certificate *cert, u8 *p, s32 length) {
    Tag tag;
    u32 unread[8]; /* never used: the frame has room for it */
    u8 *body;
    s32 size, used, n, read;
    u32 kind, method;

    n = asn1_read_tag(&tag, p);
    p += n;
    used = n;
    if (tag.identifier != 0x30) {
        return 0;
    }
    body = p;
    n = asn1_read_tag(&tag, p);
    p += n;
    used += n;
    if (tag.identifier != 0x30) {
        return 0;
    }
    size = n + tag.length;
    read = cert_parse_body(cert, p, tag.length);
    if (read != tag.length) {
        return 0;
    }
    p += read;
    used += read;
    switch (cert->signature_algorithm) {
    case 1:
        rt_md2(body, size, cert->md_digest);
        break;
    case 2:
        rt_md4(body, size, cert->md_digest);
        break;
    case 3:
        rt_md5(body, size, cert->md_digest);
        break;
    case 4:
        rt_sha1(body, size, &cert->digest, 20);
        break;
    default:
        return 0;
    }
    n = asn1_read_tag(&tag, p);
    p += n;
    used += n;
    if (tag.identifier != 0x30) {
        goto wrong;
    }
    n = asn1_read_tag(&tag, p);
    p += n;
    used += n;
    if (tag.identifier != 6) {
        goto wrong;
    }
    method = asn1_lookup_oid(p, tag.length);
    /* FAKEMATCH: an empty barrier. On the disc an insn that leaves no code takes an issue slot of sched2 in front of this step, so
     * the load of tag.f10 goes before the first constant of the switch; no C form gives one there. */
    __asm__("");
    p += tag.length;
    used += tag.length;
    switch (method) {
    case 8:
        kind = 1;
        break;
    case 9:
        kind = 2;
        break;
    case 10:
        kind = 3;
        break;
    case 11:
        kind = 4;
        break;
    default:
        return 0;
    }
    if (kind != cert->signature_algorithm) {
        cert->f14 = (cert->f14 & ~0x10) | 8;
    }
    n = asn1_read_tag(&tag, p);
    p += n;
    used += n;
    if (tag.identifier != 5) {
        libc_assert_fail(cert_source_file_path, 0x300, str_item_n_type_null_tag);
    }
    p += tag.length;
    used += tag.length;
    /* FAKEMATCH: the same behind this step: the insns of the next call keep their order only when sched2 ends its block here. */
    __asm__("");
    n = asn1_read_tag(&tag, p);
    p += n;
    used += n;
    if (tag.identifier == 3) {
        libc_memcpy(&cert->signature[0x100 - tag.length], p, tag.length);
    } else {
    wrong:
        return 0;
    }
    used += tag.length;
    return used == length ? used : 0;
}
