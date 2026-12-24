/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"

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
extern void func_0011EAA0(char *file, s32 line, char *expr);
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EE1550(const void *key, s32 length);
extern u32 func_01EE2760(Names *out, u8 *p, u32 size);
extern s32 func_01EE2A40(TimeValue *value, const char *text, s32 result);
extern s32 func_01EE2B90(TimeValue *value, const char *text, s32 result);

/* Reads one tag with its length; returns the bytes read. */
s32 func_01EE1808(Tag *t, u8 *p) {
    u32 c = *p++;
    s32 n = 1;
    t->f4 = c & 0xC0;
    t->f8 = c & 0x20;
    t->fC = c & 0x1F;
    t->f0 = c;
    if (c != 0) {
        u32 l = *p++;
        n = 2;
        t->f10 = l;
        if (l & 0x80) {
            if (l == 0x81) {
                t->f10 = *p++;
                n = 3;
            } else if (l == 0x82) {
                t->f10 = *p++ << 8;
                t->f10 += *p++;
                n = 4;
            }
        }
    }
    if (t->f0 == 3 && *p == 0) {
        n++;
        t->f10--;
    }
    return n;
}

/* Reads an encoded certificate body: version, serial number, signature method, issuer, validity, subject and public key; returns the bytes read.
   The reader of a tag stands above it in the same file: the compiler uses what it knows of its registers. */
u32 func_01EE1DD8(Certificate *cert, u8 *p, u32 size)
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
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 == 0xA0) {
            n = func_01EE1808(&item, p);
            p += n;
            parsed += n;
            if (item.f0 != 2) {
                func_0011EAA0(D_0019A9A0, 853, D_0019AA88);
            }
            cert->version = *p++;
            parsed++;
        } else {
            if (item.f0 != 2) {
                func_0011EAA0(D_0019A9A0, 861, D_0019AA88);
            }
            if (item.f0 == 2) {
                n = item.f10 > sizeof(cert->serial) ? sizeof(cert->serial) : item.f10;
                func_0011A370(cert->serial + sizeof(cert->serial) - n, p + (item.f10 - n), n);
                cert->serial_length = n;
            }
            p += item.f10;
            parsed += item.f10;
            break;
        }
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        func_0011EAA0(D_0019A9A0, 887, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 != 6) {
            func_0011EAA0(D_0019A9A0, 896, D_0019AAC8);
        }
        if (item.f0 == 6) {
            method = func_01EE1550(p, item.f10);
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
                func_0011EAA0(D_0019A9A0, 916, D_0019AAE0);
                break;
            }
        }
        p += item.f10;
        parsed += item.f10;
        n = func_01EE1808(&item, p);
        if (item.f0 != 5) {
            func_0011EAA0(D_0019A9A0, 924, D_0019AA70);
        }
        p += n;
        parsed += n;
        p += item.f10;
        parsed += item.f10;
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        func_0011EAA0(D_0019A9A0, 937, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = func_01EE2760(&cert->issuer, p, item.f10);
        if (n != item.f10) {
            func_0011EAA0(D_0019A9A0, 941, D_0019AAE8);
        }
    }
    p += item.f10;
    parsed += item.f10;
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        func_0011EAA0(D_0019A9A0, 951, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 == 0x17) {
            skip = func_01EE2A40(&cert->start, (char *)p, item.f10);
        } else if (item.f0 == 0x18) {
            skip = func_01EE2B90(&cert->start, (char *)p, item.f10);
        } else {
            func_0011EAA0(D_0019A9A0, 969, D_0019AAE0);
            skip = item.f10;
        }
        if (skip != item.f10) {
            func_0011EAA0(D_0019A9A0, 973, D_0019AAE8);
        }
        p += skip;
        parsed += skip;
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 == 0x17) {
            skip = func_01EE2A40(&cert->end, (char *)p, item.f10);
        } else if (item.f0 == 0x18) {
            skip = func_01EE2B90(&cert->end, (char *)p, item.f10);
        } else {
            func_0011EAA0(D_0019A9A0, 993, D_0019AAE0);
            skip = item.f10;
        }
        if (skip != item.f10) {
            func_0011EAA0(D_0019A9A0, 997, D_0019AAE8);
        }
        p += skip;
        parsed += skip;
    } else {
        p += item.f10;
        parsed += item.f10;
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        func_0011EAA0(D_0019A9A0, 1014, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = func_01EE2760(&cert->subject, p, item.f10);
        if (n != item.f10) {
            func_0011EAA0(D_0019A9A0, 1018, D_0019AAE8);
        }
    }
    p += item.f10;
    parsed += item.f10;
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        func_0011EAA0(D_0019A9A0, 1028, D_0019AAA8);
    }
    if (item.f0 == 0x30) {
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 != 0x30) {
            func_0011EAA0(D_0019A9A0, 1035, D_0019AAA8);
        }
        if (item.f0 == 0x30) {
            key_method = 0;
            n = func_01EE1808(&item, p);
            p += n;
            parsed += n;
            if (item.f0 == 6) {
                key_method = func_01EE1550(p, item.f10);
            }
            if (key_method != 1) {
                func_0011EAA0(D_0019A9A0, 1047, D_0019AB08);
            }
            p += item.f10;
            parsed += item.f10;
            n = func_01EE1808(&item, p);
            p += n;
            parsed += n;
            if (item.f0 != 5) {
                func_0011EAA0(D_0019A9A0, 1055, D_0019AA70);
            }
            p += item.f10;
            parsed += item.f10;
        } else {
            p += item.f10;
            parsed += item.f10;
        }
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 != 3) {
            func_0011EAA0(D_0019A9A0, 1071, D_0019AB18);
        }
        if (item.f0 == 3) {
            n = func_01EE1808(&item, p);
            p += n;
            parsed += n;
            if (item.f0 != 0x30) {
                func_0011EAA0(D_0019A9A0, 1078, D_0019AAA8);
            }
            if (item.f0 == 0x30) {
                n = func_01EE1808(&item, p);
                p += n;
                parsed += n;
                if (item.f0 != 2) {
                    func_0011EAA0(D_0019A9A0, 1086, D_0019AA88);
                }
                if (item.f0 == 2) {
                    if (item.f10 & 1) {
                        if (*p == 0) {
                            item.f10--;
                            p++;
                            parsed++;
                        } else {
                            func_0011EAA0(D_0019A9A0, 1102, D_0019AAE0);
                        }
                    }
                    if (item.f10 > sizeof(cert->key)) {
                        func_0011EAA0(D_0019A9A0, 1105, D_0019AB38);
                    }
                    if (item.f10 <= sizeof(cert->key)) {
                        func_0011A518(cert->key, 0, sizeof(cert->key));
                        func_0011A370(cert->key + sizeof(cert->key) - item.f10, p, item.f10);
                        cert->key_length = item.f10;
                    }
                }
                p += item.f10;
                parsed += item.f10;
                n = func_01EE1808(&item, p);
                p += n;
                parsed += n;
                if (item.f0 != 2) {
                    func_0011EAA0(D_0019A9A0, 1125, D_0019AA88);
                }
                if (item.f0 == 2) {
                    cert->exponent = 0;
                    for (i = 0; i < item.f10; i++) {
                        cert->exponent <<= 8;
                        cert->exponent += *p++;
                        parsed++;
                    }
                } else {
                    p += item.f10;
                    parsed += item.f10;
                }
            } else {
                p += item.f10;
                parsed += item.f10;
            }
        } else {
            p += item.f10;
            parsed += item.f10;
        }
    } else {
        p += item.f10;
        parsed += item.f10;
    }
    while (parsed < size) {
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if ((item.f0 & 0xE0) != 0xA0) {
            func_0011EAA0(D_0019A9A0, 1170, D_0019AB60);
        }
        p += item.f10;
        parsed += item.f10;
    }
    if (parsed != size) {
        func_0011EAA0(D_0019A9A0, 1178, D_0019ABB0);
    }
    return parsed;
}
