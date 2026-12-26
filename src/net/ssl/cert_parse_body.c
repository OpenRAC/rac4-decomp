/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 identifier; u32 tag_class; u32 constructed; u32 tag_number; u32 length; } Tag;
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
    u8 digest[0x14];
    Names subject;
    Names issuer;
    u8 key[0x100];
} Certificate;

extern char cert_source_file_path[];
extern char str_item_n_type_null_tag[];
extern char str_item_n_type_integer_tag[];
extern char str_item_n_type_sequence_tag[];
extern char str_item_n_type_oid_tag[];
extern char cert_assert_false_text[];
extern char str_n_parse_size_item_n_size[];
extern char str_oid_oid_rsa[];
extern char str_item_n_type_bitstring_tag[];
extern char str_item_n_size_sizeof_p_cert[];
extern char str_item_n_type_class_mask_form[];
extern char str_n_parsed_n_msg_size_2[];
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
    tag->tag_class = first_byte & 0xC0;
    tag->constructed = first_byte & 0x20;
    tag->tag_number = first_byte & 0x1F;
    tag->identifier = first_byte;
    if (first_byte != 0) {
        u32 length = *data++;
        header_size = 2;
        tag->length = length;
        if (length & 0x80) {
            if (length == 0x81) {
                tag->length = *data++;
                header_size = 3;
            } else if (length == 0x82) {
                tag->length = *data++ << 8;
                tag->length += *data++;
                header_size = 4;
            }
        }
    }
    if (tag->identifier == 3 && *data == 0) {
        header_size++;
        tag->length--;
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
        if (item.identifier == 0xA0) {
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.identifier != 2) {
                libc_assert_fail(cert_source_file_path, 853, str_item_n_type_integer_tag);
            }
            cert->version = *cursor++;
            parsed++;
        } else {
            if (item.identifier != 2) {
                libc_assert_fail(cert_source_file_path, 861, str_item_n_type_integer_tag);
            }
            if (item.identifier == 2) {
                n = item.length > sizeof(cert->serial) ? sizeof(cert->serial) : item.length;
                libc_memcpy(cert->serial + sizeof(cert->serial) - n, cursor + (item.length - n), n);
                cert->serial_length = n;
            }
            cursor += item.length;
            parsed += item.length;
            break;
        }
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.identifier != 0x30) {
        libc_assert_fail(cert_source_file_path, 887, str_item_n_type_sequence_tag);
    }
    if (item.identifier == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.identifier != 6) {
            libc_assert_fail(cert_source_file_path, 896, str_item_n_type_oid_tag);
        }
        if (item.identifier == 6) {
            method = asn1_lookup_oid(cursor, item.length);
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
                libc_assert_fail(cert_source_file_path, 916, cert_assert_false_text);
                break;
            }
        }
        cursor += item.length;
        parsed += item.length;
        n = asn1_read_tag(&item, cursor);
        if (item.identifier != 5) {
            libc_assert_fail(cert_source_file_path, 924, str_item_n_type_null_tag);
        }
        cursor += n;
        parsed += n;
        cursor += item.length;
        parsed += item.length;
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.identifier != 0x30) {
        libc_assert_fail(cert_source_file_path, 937, str_item_n_type_sequence_tag);
    }
    if (item.identifier == 0x30) {
        n = cert_parse_name(&cert->issuer, cursor, item.length);
        if (n != item.length) {
            libc_assert_fail(cert_source_file_path, 941, str_n_parse_size_item_n_size);
        }
    }
    cursor += item.length;
    parsed += item.length;
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.identifier != 0x30) {
        libc_assert_fail(cert_source_file_path, 951, str_item_n_type_sequence_tag);
    }
    if (item.identifier == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.identifier == 0x17) {
            skip = cert_parse_utc_time(&cert->start, (char *)cursor, item.length);
        } else if (item.identifier == 0x18) {
            skip = cert_parse_generalized_time(&cert->start, (char *)cursor, item.length);
        } else {
            libc_assert_fail(cert_source_file_path, 969, cert_assert_false_text);
            skip = item.length;
        }
        if (skip != item.length) {
            libc_assert_fail(cert_source_file_path, 973, str_n_parse_size_item_n_size);
        }
        cursor += skip;
        parsed += skip;
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.identifier == 0x17) {
            skip = cert_parse_utc_time(&cert->end, (char *)cursor, item.length);
        } else if (item.identifier == 0x18) {
            skip = cert_parse_generalized_time(&cert->end, (char *)cursor, item.length);
        } else {
            libc_assert_fail(cert_source_file_path, 993, cert_assert_false_text);
            skip = item.length;
        }
        if (skip != item.length) {
            libc_assert_fail(cert_source_file_path, 997, str_n_parse_size_item_n_size);
        }
        cursor += skip;
        parsed += skip;
    } else {
        cursor += item.length;
        parsed += item.length;
    }
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.identifier != 0x30) {
        libc_assert_fail(cert_source_file_path, 1014, str_item_n_type_sequence_tag);
    }
    if (item.identifier == 0x30) {
        n = cert_parse_name(&cert->subject, cursor, item.length);
        if (n != item.length) {
            libc_assert_fail(cert_source_file_path, 1018, str_n_parse_size_item_n_size);
        }
    }
    cursor += item.length;
    parsed += item.length;
    n = asn1_read_tag(&item, cursor);
    cursor += n;
    parsed += n;
    if (item.identifier != 0x30) {
        libc_assert_fail(cert_source_file_path, 1028, str_item_n_type_sequence_tag);
    }
    if (item.identifier == 0x30) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.identifier != 0x30) {
            libc_assert_fail(cert_source_file_path, 1035, str_item_n_type_sequence_tag);
        }
        if (item.identifier == 0x30) {
            key_method = 0;
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.identifier == 6) {
                key_method = asn1_lookup_oid(cursor, item.length);
            }
            if (key_method != 1) {
                libc_assert_fail(cert_source_file_path, 1047, str_oid_oid_rsa);
            }
            cursor += item.length;
            parsed += item.length;
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.identifier != 5) {
                libc_assert_fail(cert_source_file_path, 1055, str_item_n_type_null_tag);
            }
            cursor += item.length;
            parsed += item.length;
        } else {
            cursor += item.length;
            parsed += item.length;
        }
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if (item.identifier != 3) {
            libc_assert_fail(cert_source_file_path, 1071, str_item_n_type_bitstring_tag);
        }
        if (item.identifier == 3) {
            n = asn1_read_tag(&item, cursor);
            cursor += n;
            parsed += n;
            if (item.identifier != 0x30) {
                libc_assert_fail(cert_source_file_path, 1078, str_item_n_type_sequence_tag);
            }
            if (item.identifier == 0x30) {
                n = asn1_read_tag(&item, cursor);
                cursor += n;
                parsed += n;
                if (item.identifier != 2) {
                    libc_assert_fail(cert_source_file_path, 1086, str_item_n_type_integer_tag);
                }
                if (item.identifier == 2) {
                    if (item.length & 1) {
                        if (*cursor == 0) {
                            item.length--;
                            cursor++;
                            parsed++;
                        } else {
                            libc_assert_fail(cert_source_file_path, 1102, cert_assert_false_text);
                        }
                    }
                    if (item.length > sizeof(cert->key)) {
                        libc_assert_fail(cert_source_file_path, 1105, str_item_n_size_sizeof_p_cert);
                    }
                    if (item.length <= sizeof(cert->key)) {
                        libc_memset(cert->key, 0, sizeof(cert->key));
                        libc_memcpy(cert->key + sizeof(cert->key) - item.length, cursor, item.length);
                        cert->key_length = item.length;
                    }
                }
                cursor += item.length;
                parsed += item.length;
                n = asn1_read_tag(&item, cursor);
                cursor += n;
                parsed += n;
                if (item.identifier != 2) {
                    libc_assert_fail(cert_source_file_path, 1125, str_item_n_type_integer_tag);
                }
                if (item.identifier == 2) {
                    cert->exponent = 0;
                    for (i = 0; i < item.length; i++) {
                        cert->exponent <<= 8;
                        cert->exponent += *cursor++;
                        parsed++;
                    }
                } else {
                    cursor += item.length;
                    parsed += item.length;
                }
            } else {
                cursor += item.length;
                parsed += item.length;
            }
        } else {
            cursor += item.length;
            parsed += item.length;
        }
    } else {
        cursor += item.length;
        parsed += item.length;
    }
    while (parsed < size) {
        n = asn1_read_tag(&item, cursor);
        cursor += n;
        parsed += n;
        if ((item.identifier & 0xE0) != 0xA0) {
            libc_assert_fail(cert_source_file_path, 1170, str_item_n_type_class_mask_form);
        }
        cursor += item.length;
        parsed += item.length;
    }
    if (parsed != size) {
        libc_assert_fail(cert_source_file_path, 1178, str_n_parsed_n_msg_size_2);
    }
    return parsed;
}
