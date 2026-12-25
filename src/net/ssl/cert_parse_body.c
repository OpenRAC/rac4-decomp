/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; } Tag;
typedef struct { u8 hash[0x10]; char name[0x40]; } Names;
typedef struct {
    u8 f0[0x10];
    u32 version;
    s32 f14;
    s32 algorithm;
    u32 serial_length;
    u32 key_length;
    u32 exponent;
    u8 f28[8];
    TimeValue start;
    TimeValue end;
    u8 serial[0x14];
    u8 f54[0x14];
    Names subject;
    Names issuer;
    u8 key[0x100];
} Certificate;

extern char D_0019A9A0[];
extern char D_0019AA70[];
extern char D_0019AA88[];
extern char D_0019AAA8[];
extern char D_0019AAC8[];
extern char D_0019AAE0[];
extern char D_0019AAE8[];
extern char D_0019AB08[];
extern char D_0019AB18[];
extern char D_0019AB38[];
extern char D_0019AB60[];
extern char D_0019ABB0[];
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 asn1_lookup_oid(const void *key, s32 length);
extern u32 cert_parse_name(Names *out, u8 *p, u32 size);
extern s32 cert_parse_utc_time(TimeValue *value, const char *text, s32 result);
extern s32 cert_parse_generalized_time(TimeValue *value, const char *text, s32 result);

/* Reads one tag with its length; returns the bytes read. */
s32 asn1_read_tag(Tag *tag, u8 *data) {
    u32 first_byte = *data++;
    s32 header_size = 1;
    tag->f4 = first_byte & 0xC0;
    tag->f8 = first_byte & 0x20;
    tag->fC = first_byte & 0x1F;
    tag->f0 = first_byte;
    if (first_byte != 0) {
        u32 length = *data++;
        header_size = 2;
        tag->f10 = length;
        if (length & 0x80) {
            if (length == 0x81) {
                tag->f10 = *data++;
                header_size = 3;
            } else if (length == 0x82) {
                tag->f10 = *data++ << 8;
                tag->f10 += *data++;
                header_size = 4;
            }
        }
    }
    if (tag->f0 == 3 && *data == 0) {
        header_size++;
        tag->f10--;
    }
    return header_size;
}

/* Reads an encoded certificate body: version, serial number, signature method, issuer, validity,
   subject and public key; returns the bytes read. */
/* Reads an encoded certificate body: version, serial number, signature method, issuer, validity, subject and public key; returns the bytes read.
   The reader of a tag stands above it in the same file: the compiler uses what it knows of its registers. */
u32 cert_parse_body(Certificate *cert, u8 *cursor, u32 size)
{
    Tag item;
    u32 parsed;
    u32 n;
    u32 skip;
    u32 i;
    u32 method;
    s32 key_method;

    parsed = 0;
    cert->version = 0;
    for (;;) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 == 0xA0) {
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.f0 != 2) {
                libc_assert_fail(D_0019A9A0, 853, D_0019AA88);
            }
            cert->version = *cursor++;
            parsed++;
        } else {
            if (item.f0 != 2) {
                libc_assert_fail(D_0019A9A0, 861, D_0019AA88);
            }
            if (item.f0 == 2) {
                n = item.f10 > sizeof(cert->serial) ? sizeof(cert->serial) : item.f10;
                libc_memcpy(cert->serial + sizeof(cert->serial) - n, cursor + (item.f10 - n), n);
                cert->serial_length = n;
            }
            cursor += item.f10;
            parsed += item.f10;
            break;
        }
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.f0 != 0x30) {
        libc_assert_fail(D_0019A9A0, 887, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 != 6) {
            libc_assert_fail(D_0019A9A0, 896, D_0019AAC8);
        }
        if (item.f0 == 6) {
            method = asn1_lookup_oid(cursor, item.f10);
            switch (method) {
            case 8:
                cert->algorithm = 1;
                break;
            case 9:
                cert->algorithm = 2;
                break;
            case 10:
                cert->algorithm = 3;
                break;
            case 11:
                cert->algorithm = 4;
                break;
            default:
                libc_assert_fail(D_0019A9A0, 916, D_0019AAE0);
                break;
            }
        }
        cursor += item.f10;
        parsed += item.f10;
        n = asn1_read_tag(&item, cursor);
        if (item.f0 != 5) {
            libc_assert_fail(D_0019A9A0, 924, D_0019AA70);
        }
        cursor += n;
        parsed += n;
        cursor += item.f10;
        parsed += item.f10;
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.f0 != 0x30) {
        libc_assert_fail(D_0019A9A0, 937, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = cert_parse_name(&cert->issuer, cursor, item.f10);
        if (n != item.f10) {
            libc_assert_fail(D_0019A9A0, 941, D_0019AAE8);
        }
    }
    cursor += item.f10;
    parsed += item.f10;
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.f0 != 0x30) {
        libc_assert_fail(D_0019A9A0, 951, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 == 0x17) {
            skip = cert_parse_utc_time(&cert->start, (char *)cursor, item.f10);
        } else if (item.f0 == 0x18) {
            skip = cert_parse_generalized_time(&cert->start, (char *)cursor, item.f10);
        } else {
            libc_assert_fail(D_0019A9A0, 969, D_0019AAE0);
            skip = item.f10;
        }
        if (skip != item.f10) {
            libc_assert_fail(D_0019A9A0, 973, D_0019AAE8);
        }
        cursor += skip;
        parsed += skip;
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 == 0x17) {
            skip = cert_parse_utc_time(&cert->end, (char *)cursor, item.f10);
        } else if (item.f0 == 0x18) {
            skip = cert_parse_generalized_time(&cert->end, (char *)cursor, item.f10);
        } else {
            libc_assert_fail(D_0019A9A0, 993, D_0019AAE0);
            skip = item.f10;
        }
        if (skip != item.f10) {
            libc_assert_fail(D_0019A9A0, 997, D_0019AAE8);
        }
        cursor += skip;
        parsed += skip;
    } else {
        cursor += item.f10;
        parsed += item.f10;
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.f0 != 0x30) {
        libc_assert_fail(D_0019A9A0, 1014, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = cert_parse_name(&cert->subject, cursor, item.f10);
        if (n != item.f10) {
            libc_assert_fail(D_0019A9A0, 1018, D_0019AAE8);
        }
    }
    cursor += item.f10;
    parsed += item.f10;
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.f0 != 0x30) {
        libc_assert_fail(D_0019A9A0, 1028, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 != 0x30) {
            libc_assert_fail(D_0019A9A0, 1035, D_0019AAA8);
        }
        if (item.f0 == 0x30) {
            key_method = 0;
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.f0 == 6) {
                key_method = asn1_lookup_oid(cursor, item.f10);
            }
            if (key_method != 1) {
                libc_assert_fail(D_0019A9A0, 1047, D_0019AB08);
            }
            cursor += item.f10;
            parsed += item.f10;
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.f0 != 5) {
                libc_assert_fail(D_0019A9A0, 1055, D_0019AA70);
            }
            cursor += item.f10;
            parsed += item.f10;
        } else {
            cursor += item.f10;
            parsed += item.f10;
        }
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.f0 != 3) {
            libc_assert_fail(D_0019A9A0, 1071, D_0019AB18);
        }
        if (item.f0 == 3) {
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.f0 != 0x30) {
                libc_assert_fail(D_0019A9A0, 1078, D_0019AAA8);
            }
            if (item.f0 == 0x30) {
                n = asn1_read_tag(&item, cursor);
                cursor += n;
                parsed += n;
                if (item.f0 != 2) {
                    libc_assert_fail(D_0019A9A0, 1086, D_0019AA88);
                }
                if (item.f0 == 2) {
                    if (item.f10 & 1) {
                        if (*cursor == 0) {
                            item.f10--;
                            cursor++;
                            parsed++;
                        } else {
                            libc_assert_fail(D_0019A9A0, 1102, D_0019AAE0);
                        }
                    }
                    if (item.f10 > sizeof(cert->key)) {
                        libc_assert_fail(D_0019A9A0, 1105, D_0019AB38);
                    }
                    if (item.f10 <= sizeof(cert->key)) {
                        libc_memset(cert->key, 0, sizeof(cert->key));
                        libc_memcpy(cert->key + sizeof(cert->key) - item.f10, cursor, item.f10);
                        cert->key_length = item.f10;
                    }
                }
                cursor += item.f10;
                parsed += item.f10;
                n = asn1_read_tag(&item, cursor);
                cursor += n;
                parsed += n;
                if (item.f0 != 2) {
                    libc_assert_fail(D_0019A9A0, 1125, D_0019AA88);
                }
                if (item.f0 == 2) {
                    cert->exponent = 0;
                    for (i = 0; i < item.f10; i++) {
                        cert->exponent <<= 8;
                        cert->exponent += *cursor++;
                        parsed++;
                    }
                } else {
                    cursor += item.f10;
                    parsed += item.f10;
                }
            } else {
                cursor += item.f10;
                parsed += item.f10;
            }
        } else {
            cursor += item.f10;
            parsed += item.f10;
        }
    } else {
        cursor += item.f10;
        parsed += item.f10;
    }
    while (parsed < size) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if ((item.f0 & 0xE0) != 0xA0) {
            libc_assert_fail(D_0019A9A0, 1170, D_0019AB60);
        }
        cursor += item.f10;
        parsed += item.f10;
    }
    if (parsed != size) {
        libc_assert_fail(D_0019A9A0, 1178, D_0019ABB0);
    }
    return parsed;
}
